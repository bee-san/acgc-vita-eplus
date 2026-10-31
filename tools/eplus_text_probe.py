#!/usr/bin/env python3
"""Validate e+ BMG text and render disc-owned glyphs without running the game.

Outputs contain original game data and belong in a private, ignored directory.
This proves resource decoding, not gameplay or Vita graphics compatibility.
"""
from __future__ import annotations

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import zlib


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def be32(data: bytes, offset: int) -> int:
    return struct.unpack_from('>I', data, offset)[0]


def rarc_members(data: bytes) -> dict[str, bytes]:
    if data[:4] != b'RARC' or be32(data, 4) > len(data):
        raise ValueError('Not a complete RARC archive')
    base = be32(data, 8)
    data_start = base + be32(data, 12)
    count, entries = struct.unpack_from('>II', data, base + 8)
    string_size, strings = struct.unpack_from('>II', data, base + 16)
    entries += base
    strings += base
    if entries + count * 20 > len(data) or strings + string_size > len(data):
        raise ValueError('RARC metadata outside archive')
    result = {}
    for index in range(count):
        _, _, flags, name_offset, offset, size, _ = struct.unpack_from('>HHHHIII', data, entries + 20 * index)
        if flags & 0x0200:
            continue
        if name_offset >= string_size:
            raise ValueError('RARC name outside string table')
        end = data.find(b'\0', strings + name_offset, strings + string_size)
        if end < 0:
            raise ValueError('Unterminated RARC member name')
        name = data[strings + name_offset:end].decode('ascii')
        if name in result or data_start + offset + size > len(data):
            raise ValueError('Duplicate or out-of-range RARC member')
        result[name] = data[data_start + offset:data_start + offset + size]
    return result


def yaz0(data: bytes) -> bytes:
    if data[:4] != b'Yaz0':
        return data
    expected = be32(data, 4)
    if expected > 32 * 1024 * 1024:
        raise ValueError('Unexpectedly large e+ data module')
    out = bytearray()
    pos = 16
    while len(out) < expected:
        flags = data[pos]
        pos += 1
        for bit in range(7, -1, -1):
            if len(out) == expected:
                break
            if flags & (1 << bit):
                out.append(data[pos])
                pos += 1
            else:
                first, second = data[pos:pos + 2]
                pos += 2
                length = first >> 4
                distance = ((first & 15) << 8) | second
                if length == 0:
                    length = data[pos] + 0x12
                    pos += 1
                else:
                    length += 2
                if distance >= len(out) or len(out) + length > expected:
                    raise ValueError('Invalid Yaz0 back-reference')
                for _ in range(length):
                    out.append(out[-distance - 1])
    return bytes(out)


class Bmg:
    def __init__(self, data: bytes):
        if data[:8] != b'MESGbmg1' or data[32:36] != b'INF1':
            raise ValueError('Expected e+ MESGbmg1/INF1 resource')
        self.data = data
        inf_size = be32(data, 36)
        self.count, stride = struct.unpack_from('>HH', data, 40)
        if stride < 4 or 16 + self.count * stride > inf_size:
            raise ValueError('Invalid INF1 entries')
        # Both INF1 length conventions occur on the original e+ disc. DAT1
        # follows the aligned entry table, as in the game's original loader.
        dat = (48 + self.count * stride + 31) & ~31
        if inf_size not in (dat, dat - 32):
            raise ValueError('INF1 size disagrees with the aligned entry table')
        if data[dat:dat + 4] != b'DAT1':
            raise ValueError('Expected DAT1 section after INF1')
        dat_size = be32(data, dat + 4)
        # e+ stores DAT payload bytes, excluding the eight-byte header.
        if dat + 8 + dat_size > len(data):
            raise ValueError('DAT1 outside resource')
        offsets = [be32(data, 48 + index * stride) for index in range(self.count)]
        offsets.append(dat_size)
        if any(a > b for a, b in zip(offsets, offsets[1:])):
            raise ValueError('BMG offsets are unordered or outside DAT1')
        self.ranges = [(dat + 8 + a, dat + 8 + b) for a, b in zip(offsets, offsets[1:])]

    def message(self, index: int) -> bytes:
        start, end = self.ranges[index]
        return self.data[start:end]


PICTOGRAMS = {
    'anger symbol': '💢', 'smile': '☺', 'surprise': '😲', 'laugh': '😆', 'angry': '😠', 'scared': '😱',
    'paw prints': '🐾', 'key': '🔑', 'letter': '✉', 'bell bag': '💰', 'star': '★', 'sun': '☀', 'cloud': '☁',
    'umbrella': '☂', 'snowman': '☃', 'wind': '🌀', 'multiply': '×', 'division': '÷', 'dog': '🐶', 'cat': '🐱',
    'rabbit': '🐰', 'bird': '🐦', 'cow': '🐮', 'pig': '🐷', 'fish': '🐟', 'insect': '🐛', 'skull': '💀',
    'clover': '🍀', 'circle': '○', 'cross': '✕', 'square': '□', 'triangle': '△',
}


def charmap(path: Path) -> list[dict[int, str]]:
    result = [{}, {}, {}]
    for match in re.finditer(r'^#define CHAR_PP_(?:(KANJI[01])_)?(\d{3})\s+\d+\s*//\s*(.*)$', path.read_text(), re.M):
        name, code, label = match.groups()
        # Decomp map names describe the original character tables, not the
        # renderer texture order: font2 is KANJI1, font3 is KANJI0.
        bank = {'KANJI0': 2, 'KANJI1': 1, None: 0}[name]
        label = {'(space)': ' ', '\\n': '\n', 'heart': '♥', 'water droplet': '💧'}.get(label, label)
        # r6 (2026-10-31): pictograms the message renderer draws get their Unicode look-alike instead of being
        # dropped from the hook text (r5 skipped them, so a drawn ★ or 💢 was missing from the page text).
        # The Gyroid icon has no Unicode equivalent and stays unmapped.
        label = PICTOGRAMS.get(label, label)
        result[bank][int(code)] = label if len(label) == 1 else '�'
    # This kanji-bank glyph is evening (夕), not katakana タ. Confirmed by
    # the actual font2 atlas and message 2614's ruby reading 'ゆうやけ'.
    result[1][31] = '夕'
    return result


def control_sizes(path: Path) -> list[int]:
    source = path.read_text()
    table = source.split('mFont_cont_info_tbl[mFont_CONT_CODE_NUM] = {', 1)[1].split('};', 1)[0]
    return [int(size) for size in re.findall(r'\{\s*(\d+),', table)]


def tokens(data: bytes, sizes: list[int], *, kanji_level: int = 5):
    """Yield bounded glyph/control/tag records; retain unsupported tag semantics."""
    offset = 0
    bank = 0
    while offset < len(data):
        code = data[offset]
        if code == 0x7f:
            if offset + 2 > len(data) or data[offset + 1] >= len(sizes):
                raise ValueError(f'Invalid control at {offset}')
            command = data[offset + 1]
            size = sizes[command]
            if offset + size > len(data):
                raise ValueError(f'Truncated control at {offset}')
            yield {'kind': 'control', 'id': command, 'offset': offset}
            if command in (0, 1):
                return
            if command == 124:
                # FONT_KIGOU is an inline font3 glyph, not a persistent bank
                # switch. The renderer draws its third byte then resets.
                yield {'kind': 'glyph', 'bank': 2, 'code': data[offset + 2]}
                bank = 0
            offset += size
        elif code == 0x80:
            if offset + 5 > len(data):
                raise ValueError(f'Truncated tag at {offset}')
            size, group = data[offset + 1:offset + 3]
            tag_id = int.from_bytes(data[offset + 3:offset + 5], 'big')
            if size < 5 or offset + size > len(data):
                raise ValueError(f'Invalid tag length at {offset}')
            params = data[offset + 5:offset + size]
            yield {'kind': 'tag', 'group': group, 'id': tag_id, 'offset': offset}
            if group == 1 and tag_id in (1, 2):
                return
            if group == 1 and tag_id == 5:
                if not params:
                    raise ValueError('Kanji-bank tag has no parameter')
                value = params[0]
                level = value if value < 10 else value - 10
                bank = (1 if value < 10 else 2) if level <= kanji_level else 0
            elif group == 255 and tag_id == 2:
                if not params:
                    raise ValueError('Ruby tag has no base length')
                base_count = params[0]
                if offset + size + base_count > len(data):
                    raise ValueError('Ruby base extends outside message')
                reading = params[1:]
                base = data[offset + size:offset + size + base_count]
                for glyph in reading if bank == 0 else base:
                    yield {'kind': 'glyph', 'bank': bank, 'code': glyph, 'ruby': True}
                size += base_count
                bank = 0
            offset += size
        else:
            yield {'kind': 'glyph', 'bank': bank, 'code': code}
            offset += 1


def font_banks(data_dir: Path, source: Path, version: str) -> list[bytes]:
    module = yaz0((data_dir / 'forestd.rel.szs').read_bytes())
    config = (source / f'config/{version}/config.yml').read_text()
    expected_hash = re.search(r'object: files/forestd\.rel\s+hash: ([0-9a-f]{40})', config)
    if expected_hash is None or hashlib.sha1(module).hexdigest() != expected_hash[1]:
        raise ValueError(f'forestd.rel does not match the source configuration for {version}')
    section_count = be32(module, 12)
    section_table = be32(module, 16)
    memory_map = (data_dir / 'forestd.map').read_text(errors='replace').split('Memory map:', 1)[1]
    expected_size = int(re.search(r'^\s*\.data\s+\w+\s+([0-9a-fA-F]+)', memory_map, re.M)[1], 16)
    candidates = []
    for index in range(section_count):
        offset, size = struct.unpack_from('>II', module, section_table + index * 8)
        if size == expected_size and not offset & 1:
            candidates.append((offset, size))
    if len(candidates) != 1:
        raise ValueError('Could not uniquely match forestd .data section to original map')
    data_offset, data_size = candidates[0]
    if data_offset + data_size > len(module):
        raise ValueError('REL data section extends outside module')
    symbols = (source / f'config/{version}/forestd/symbols.txt').read_text()
    banks = []
    for bank in range(1, 4):
        match = re.search(rf'^FONT_tex_font{bank} = \.data:0x([0-9A-Fa-f]+);.*size:0x([0-9A-Fa-f]+)', symbols, re.M)
        if not match:
            raise ValueError(f'Missing font {bank} symbol for {version}')
        offset, size = (int(x, 16) for x in match.groups())
        if size != 0x18000 or offset + size > data_size:
            raise ValueError('Unexpected e+ font atlas bounds')
        banks.append(module[data_offset + offset:data_offset + offset + size])
    return banks


def i4_pixel(atlas: bytes, x: int, y: int) -> int:
    # GameCube I4 is tiled in 8x8 blocks, two pixels per byte.
    index = ((y // 8) * (384 // 8) + x // 8) * 32 + (y % 8) * 4 + (x % 8) // 2
    value = atlas[index]
    return ((value >> 4) if x % 2 == 0 else (value & 15)) * 17


def render(path: Path, glyphs: list[dict], banks: list[bytes]):
    width, height = 960, 544
    pixels = bytearray(width * height)
    x, y = 16, 16
    for item in glyphs:
        if item['kind'] != 'glyph':
            continue
        code, bank = item['code'], item['bank']
        if code == 205 or x + 24 > width - 16:
            x, y = 16, y + 36
            if code == 205:
                continue
        if y + 32 > height:
            break
        for py in range(32):
            for px in range(24):
                pixels[(y + py) * width + x + px] = i4_pixel(banks[bank], (code % 16) * 24 + px, (code // 16) * 32 + py)
        x += 24
    def chunk(kind: bytes, payload: bytes):
        return struct.pack('>I', len(payload)) + kind + payload + struct.pack('>I', zlib.crc32(kind + payload))
    raw = b''.join(b'\0' + pixels[row * width:(row + 1) * width] for row in range(height))
    image = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 0, 0, 0, 0))
    path.write_bytes(image + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data_dir', type=Path, help='Extracted, unmodified e+ disc files')
    parser.add_argument('--source-dir', type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument('--version', choices=['GAEJ01_00', 'GAEJ01_01'], default='GAEJ01_01')
    parser.add_argument('--output-dir', type=Path, required=True)
    parser.add_argument('--message-id', type=int, action='append')
    parser.add_argument('--check-native-loader', action='store_true',
                        help='Compile and test the actual game BMG loader on the LE host with sanitizers')
    args = parser.parse_args()
    args.output_dir.mkdir(parents=True, exist_ok=True)
    if any(args.output_dir.iterdir()):
        raise SystemExit('Output directory must be empty; preserve existing evidence')
    source = args.source_dir
    members = rarc_members((args.data_dir / 'forest_msg.arc').read_bytes())
    bmg = Bmg(members['msg.bin'])
    sizes = control_sizes(source / 'src/game/m_font_main.c_inc')
    mapping = charmap(source / 'include/charmap.h')
    banks = font_banks(args.data_dir, source, args.version)
    for name in ['msg.bin', 'msg_color.bmc']:
        (args.output_dir / name).write_bytes(members[name])
    loader_check = None
    if args.check_native_loader:
        compiler = shutil.which('cc')
        if compiler is None:
            raise SystemExit('A host C compiler is needed for --check-native-loader')
        executable = (args.output_dir / 'bmg-loader-test').resolve()
        subprocess.run([compiler, '-std=c99', '-O1', '-g', '-fsanitize=address,undefined',
                        str(source / 'tools/tests/eplus_bmg_loader_test.c'), '-o', str(executable)],
                       check=True, text=True, capture_output=True)
        check = subprocess.run([str(executable), str((args.output_dir / 'msg.bin').resolve()),
                                str((args.output_dir / 'msg_color.bmc').resolve())],
                               check=True, text=True, capture_output=True)
        loader_check = {'compiler': compiler, 'stdout': check.stdout, 'stderr': check.stderr,
                        'sanitizers': ['address', 'undefined']}
        (args.output_dir / 'loader-check.json').write_text(json.dumps(loader_check, indent=2) + '\n')
    tag_counts = Counter()
    bank_counts = Counter()
    failures = []
    selected = args.message_id or []
    for index in range(bmg.count):
        try:
            items = list(tokens(bmg.message(index), sizes))
            tag_counts.update(f"{x['group']}:{x['id']}" for x in items if x['kind'] == 'tag')
            bank_counts.update(x['bank'] for x in items if x['kind'] == 'glyph')
            if not args.message_id and index >= 19 and len(selected) < 4 and any(x.get('ruby') for x in items):
                selected.append(index)
        except ValueError as error:
            failures.append({'message_id': index, 'error': str(error)})
    samples = []
    for index in selected:
        items = list(tokens(bmg.message(index), sizes))
        reading = list(tokens(bmg.message(index), sizes, kanji_level=-1))
        text = ''.join(mapping[x['bank']].get(x['code'], '�') for x in reading if x['kind'] == 'glyph')
        native_text = ''.join(mapping[x['bank']].get(x['code'], '') for x in items if x['kind'] == 'glyph')
        render(args.output_dir / f'message-{index}.png', items, banks)
        samples.append({'message_id': index, 'kana_reading_text': text, 'native_unicode_text': native_text,
                        'bytes': len(bmg.message(index))})
    report = {'version': args.version, 'resource_sha256': sha(members['msg.bin']), 'message_count': bmg.count,
              'max_message_bytes': max(end - start for start, end in bmg.ranges),
              'font_bank_sha256': [sha(x) for x in banks], 'tag_counts': dict(tag_counts),
              'glyph_bank_counts': dict(bank_counts), 'decode_failures': failures, 'samples': samples,
              'native_loader_check': loader_check,
              'limitations': ['Resource decoding and glyph rendering only; no game or Vita execution.',
                              'Game commands, substitutions, choices and jumps are retained as tags, not executed.',
                              'Kana Unicode uses decomp charmap comments; sprites/icons may have no Unicode equivalent.',
                              'Unicode uses font2=KANJI1, font3=KANJI0, with font2[31] corrected to 夕; pictograms may lack a Unicode equivalent.']}
    (args.output_dir / 'report.json').write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n')
    print(json.dumps({'report': str(args.output_dir / 'report.json'), 'messages': bmg.count,
                      'decode_failures': len(failures), 'samples': selected}, ensure_ascii=False))
    return 1 if failures else 0


if __name__ == '__main__':
    raise SystemExit(main())
