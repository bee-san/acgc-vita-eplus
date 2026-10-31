#!/usr/bin/env python3
"""Pack the owner's e+ ISO into CISO, retaining every live disc byte.

Only blocks outside the boot/apploader, DOL, FST and every FST file are omitted.
Offsets and all retained bytes remain unchanged. No game data is shipped here.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

HEADER_SIZE = 0x8000
BLOCK_SIZE = 0x200000


def u32(data, offset):
    return struct.unpack_from('>I', data, offset)[0]


def disc_ranges(path):
    size = path.stat().st_size
    with path.open('rb') as stream:
        def read(offset, count):
            if offset < 0 or count < 0 or offset + count > size:
                raise ValueError(f'disc range outside source: {offset:#x}+{count:#x}')
            stream.seek(offset)
            data = stream.read(count)
            if len(data) != count:
                raise ValueError('short source read')
            return data

        header = read(0, 0x2440)
        if header[:8] != b'GAEJ01\x00\x01' or u32(header, 0x1c) != 0xc2339f3d:
            raise ValueError('requires GAEJ01 disc 0 revision 1 GameCube ISO')
        ranges = [('boot.bin+bi2.bin', 0, len(header))]
        app = read(0x2440, 0x20)
        app_size = 0x20 + u32(app, 0x14) + u32(app, 0x18)
        read(0x2440, app_size)
        ranges.append(('apploader', 0x2440, app_size))
        dol_offset, fst_offset, fst_size = (u32(header, x) for x in (0x420, 0x424, 0x428))
        dol = read(dol_offset, 0x100)
        dol_size = max([0x100] + [u32(dol, 4*i) + u32(dol, 0x90+4*i)
                                 for i in range(18) if u32(dol, 0x90+4*i)])
        read(dol_offset, dol_size)
        ranges.append(('main.dol', dol_offset, dol_size))
        fst = read(fst_offset, fst_size)
        if len(fst) < 12 or fst[0] != 1:
            raise ValueError('invalid FST root')
        count = u32(fst, 8)
        if not 1 <= count <= 1024 or count * 12 > len(fst):
            raise ValueError('invalid FST count')
        ranges.append(('fst.bin', fst_offset, fst_size))
        strings = fst[count * 12:]
        for index in range(1, count):
            off = index * 12
            if fst[off] == 1:
                continue
            if fst[off] != 0:
                raise ValueError('invalid FST entry kind')
            name_offset = u32(fst, off) & 0xffffff
            end = strings.find(b'\0', name_offset)
            if name_offset >= len(strings) or end < name_offset:
                raise ValueError('invalid FST name')
            name = strings[name_offset:end].decode('ascii')
            start, length = u32(fst, off + 4), u32(fst, off + 8)
            read(start, length)
            ranges.append((f'file:{index}:{name}', start, length))
    return ranges


def pack(source, destination):
    if source.resolve() == destination.resolve():
        raise ValueError('source and output must differ')
    ranges = disc_ranges(source)
    blocks = sorted({block for _, start, size in ranges if size
                     for block in range(start // BLOCK_SIZE, (start + size - 1) // BLOCK_SIZE + 1)})
    if not blocks or blocks[-1] >= HEADER_SIZE - 8:
        raise ValueError('disc exceeds CISO map')
    header = bytearray(HEADER_SIZE)
    header[:8] = b'CISO' + struct.pack('<I', BLOCK_SIZE)
    for block in blocks:
        header[8 + block] = 1
    destination.parent.mkdir(parents=True, exist_ok=True)
    # Exclusive creation protects both existing handoffs and original downloads.
    with source.open('rb') as original, destination.open('xb') as output:
        output.write(header)
        for block in blocks:
            original.seek(block * BLOCK_SIZE)
            data = original.read(BLOCK_SIZE)
            output.write(data)
            output.write(b'\0' * (BLOCK_SIZE - len(data)))
    physical = {logical: index for index, logical in enumerate(blocks)}

    def read_packed(stream, offset, size):
        chunks = []
        while size:
            logical, within = divmod(offset, BLOCK_SIZE)
            count = min(size, BLOCK_SIZE - within)
            if logical not in physical:
                raise ValueError('live range omitted from CISO')
            stream.seek(HEADER_SIZE + physical[logical] * BLOCK_SIZE + within)
            chunks.append(stream.read(count))
            offset += count
            size -= count
        return b''.join(chunks)

    receipts = []
    with source.open('rb') as original, destination.open('rb') as output:
        for name, offset, size in ranges:
            original.seek(offset)
            expected = original.read(size)
            actual = read_packed(output, offset, size)
            if actual != expected:
                raise ValueError(f'CISO readback differs: {name}')
            receipts.append({'name': name, 'offset': offset, 'bytes': size,
                             'sha256': hashlib.sha256(actual).hexdigest()})
    with destination.open('rb') as output:
        digest = hashlib.file_digest(output, 'sha256').hexdigest()
    return {'source': str(source.resolve()), 'output': str(destination.resolve()),
            'game': 'GAEJ01_01', 'source_bytes': source.stat().st_size,
            'output_bytes': destination.stat().st_size, 'block_size': BLOCK_SIZE,
            'retained_blocks': len(blocks), 'ranges': receipts,
            'sha256': digest}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    result = pack(args.source, args.output)
    args.output.with_suffix(args.output.suffix + '.json').write_text(json.dumps(result, indent=2) + '\n')
    print(f"Verified {len(result['ranges'])} live ranges in {result['output_bytes']:,} bytes")


if __name__ == '__main__':
    main()
