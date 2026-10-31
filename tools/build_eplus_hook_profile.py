#!/usr/bin/env python3
"""Add an explicitly custom e+ hook profile compatible with an installed Rubi worker.

The revision is a required worker-definition identifier, not a claim that this
archive is stock exporter output. Existing profile blobs remain byte-identical.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import tempfile

TITLE = 'AFEJ00001'
PROFILE_LIMIT = 1024
HEADER = 72
ROW = 20


class ProfileError(ValueError): pass


def require(condition, reason):
    if not condition: raise ProfileError(reason)


def u16(data, offset): return struct.unpack_from('<H', data, offset)[0]
def u32(data, offset): return struct.unpack_from('<I', data, offset)[0]
def sha(data): return hashlib.sha256(data).hexdigest()


def checksum(data):
    value = 2166136261
    for byte in data: value = ((value ^ byte) * 16777619) & 0xFFFFFFFF
    return value


def validate_profile(data, title, revision):
    """Mirror API57's profile parser, including its bounded filter programs."""
    n = len(data)
    require(HEADER <= n <= PROFILE_LIMIT, 'profile length outside API57 bounds')
    require(data[:8] == b'vjohook\1' and data[8:17] == title.encode('ascii'), 'profile identity differs from index')
    require(data[17:20] == bytes(3) and data[66:68] == bytes(2), 'profile reserved bytes are nonzero')
    require(data[20:52] == revision, 'profile requires a different worker definition')
    require(u32(data, 52) == n and u32(data, 68) == checksum(data[72:]), 'profile length/checksum mismatch')
    nl, nv, nf, no, ns = struct.unpack_from('<5H', data, 56)
    require(nl <= 16 and nv <= 8 and nf <= 512 and no <= PROFILE_LIMIT // 8 and ns > 0, 'profile record counts exceed API57')
    filters = HEADER + 18 * nl + 36 * nv
    ops = filters + 4 * nf
    strings = ops + 8 * no
    require(strings + ns == n and data[strings] == 0 and data[-1] == 0, 'profile program/string bounds')
    require(bool(nf) == bool(no), 'filters and programs disagree')
    ids = set()
    previous = 0
    for index in range(nf):
        at = filters + 4 * index
        ident, start = struct.unpack_from('<HH', data, at)
        end = u16(data, at + 6) if index + 1 < nf else no
        require(0 < ident < 512 and ident > previous and start < end <= no and (index or start == 0), 'filter index bounds/order')
        require(data[ops + 8 * (end - 1)] == 0, 'filter program does not end with OP_END')
        ids.add(ident); previous = ident
    for index in range(no):
        at = ops + 8 * index
        opcode, _, arg, reserved, a, b = struct.unpack_from('<4B2H', data, at)
        require(opcode <= 18 and reserved == 0 and a < ns and b < ns, 'filter opcode/string operand bounds')
        require(0 in data[strings + a:] and 0 in data[strings + b:], 'unterminated filter string')
        require(opcode != 5 or arg in ids, 'OP_CALL names an absent filter')
    at = HEADER
    for _ in range(nl):
        record = data[at:at + 18]; at += 18
        require(record[16:18] == bytes(2) and record[8] <= 15 and record[13] <= 1, 'invalid Luna record')
        require(not record[13] or (1 <= record[9] <= 3 and (not record[12] or record[12] in ids)), 'ported Luna encoding/filter')
    for _ in range(nv):
        record = data[at:at + 36]; at += 36
        require(record[12] <= 1 and record[13] <= 15 and 8 <= record[15] <= 16 and
                record[33] <= 4 and record[14] != 0 and (not record[32] or record[32] in ids), 'invalid verified record')


def read_archive(data, revision):
    require(len(revision) == 32, 'worker revision must contain32 bytes')
    require(len(data) >= 16 and data[:8] == b'vjohkdb1' and data[12:16] == bytes(4), 'invalid archive header')
    count = u32(data, 8)
    require(1 <= count <= 4096, 'archive title count outside API57 bounds')
    index_end = 16 + ROW * count
    require(index_end <= len(data), 'truncated archive index')
    result, spans, previous = {}, [], ''
    for index in range(count):
        row = data[16 + ROW * index:16 + ROW * (index + 1)]
        require(re.fullmatch(rb'[A-Z0-9]{9}', row[:9]) is not None and row[9:12] == bytes(3), 'invalid indexed title')
        title = row[:9].decode('ascii')
        require(title > previous, 'archive titles are duplicated or unsorted')
        previous = title
        offset, size = struct.unpack_from('<II', row, 12)
        require(index_end <= offset <= len(data) and 0 < size <= PROFILE_LIMIT and size <= len(data) - offset,
                'indexed profile outside archive bounds')
        blob = data[offset:offset + size]
        validate_profile(blob, title, revision)
        result[title] = blob
        spans.append((offset, offset + size))
    spans.sort()
    require(all(left[1] <= right[0] for left, right in zip(spans, spans[1:])), 'profile spans overlap')
    return result


def make_profile(module_nid, offset, signature, revision):
    require(0 <= module_nid <= 0xFFFFFFFF and 0 <= offset <= 0xFFFFFFFF and offset % 2 == 0, 'module NID/Thumb offset range or alignment')
    patch = 12 if offset & 2 else 8
    require(patch <= len(signature) <= 16, 'signature must cover the entire8/12-byte Thumb patch, at most16 bytes')
    require(len(revision) == 32, 'worker revision must contain32 bytes')
    # One verified record; UTF8=1, read-string=0, no filter, APP_VER00.01.
    record = struct.pack('<III4B16s2BH', module_nid, offset, 0, 1, 0, 1, len(signature), signature, 0, 0, 0x0001)
    body = record + b'\0'
    header = bytearray(HEADER)
    header[:8] = b'vjohook\1'; header[8:17] = TITLE.encode('ascii'); header[20:52] = revision
    struct.pack_into('<I5H', header, 52, HEADER + len(body), 0, 1, 0, 0, 1)
    struct.pack_into('<I', header, 68, checksum(body))
    blob = bytes(header) + body
    require(len(blob) == 109, 'custom profile wire size')
    validate_profile(blob, TITLE, revision)
    return blob


def encode_archive(profiles):
    require(1 <= len(profiles) <= 4096, 'extended archive title count')
    header = b'vjohkdb1' + struct.pack('<II', len(profiles), 0)
    index, blobs, offset = bytearray(), bytearray(), 16 + ROW * len(profiles)
    for title, blob in sorted(profiles.items()):
        index += title.encode('ascii') + bytes(3) + struct.pack('<II', offset, len(blob))
        blobs += blob; offset += len(blob)
    return header + index + blobs


def extend(base, module_nid, offset, signature, revision):
    profiles = read_archive(base, revision)
    require(TITLE not in profiles, TITLE + ' already exists; refusing to replace a recipe')
    custom = make_profile(module_nid, offset, signature, revision)
    result = encode_archive({**profiles, TITLE: custom})
    checked = read_archive(result, revision)
    require(all(checked[title] == blob for title, blob in profiles.items()), 'existing profile payload changed')
    return result, custom, profiles


def atomic_write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(dir=path.parent, prefix=path.name + '.', delete=False) as stream:
            temporary = Path(stream.name); stream.write(data); stream.flush(); os.fsync(stream.fileno())
        os.replace(temporary, path)
    finally:
        if temporary and temporary.exists(): temporary.unlink()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--module-nid', required=True, type=lambda value: int(value, 16))
    parser.add_argument('--offset', required=True, type=lambda value: int(value, 16))
    parser.add_argument('--signature', required=True, help='8..16 bytes of exact Thumb code, hex')
    parser.add_argument('--worker-revision', required=True, help='required installed worker definition,64 hex digits')
    parser.add_argument('--manifest', type=Path, required=True)
    parser.add_argument('--seg0', type=Path, help='optional flat game segment0 bytes for code bounds/signature check')
    parser.add_argument('--game-self-sha256', help='independently verified target SELF hash, recorded as caller supplied')
    args = parser.parse_args()
    try:
        require(len({args.base.resolve(), args.output.resolve(), args.manifest.resolve()}) == 3, 'base/output/manifest paths must differ')
        signature, revision = bytes.fromhex(args.signature), bytes.fromhex(args.worker_revision)
        require(len(args.worker_revision) == 64, 'worker revision needs exactly64 hex digits')
        if args.game_self_sha256:
            require(len(args.game_self_sha256) == 64 and len(bytes.fromhex(args.game_self_sha256)) == 32, 'SELF SHA256 must have64 hex digits')
        base = args.base.read_bytes()
        output, custom, profiles = extend(base, args.module_nid, args.offset, signature, revision)
        if args.seg0:
            code = args.seg0.read_bytes()
            require(args.offset <= len(code) and max(16, len(signature)) <= len(code) - args.offset, 'site/save window outside game segment0')
            require(code[args.offset:args.offset + len(signature)] == signature, 'site signature differs from game segment0')
        manifest = {
            'kind': 'custom-compatible-rubi-profile-extension', 'stock_exporter_output': False,
            'requires_worker_definition': revision.hex(),
            'revision_semantics': 'Exact installed worker-definition requirement; not a digest/authenticity claim for this custom catalogue.',
            'base': {'path': str(args.base.resolve()), 'bytes': len(base), 'sha256': sha(base), 'titles': len(profiles)},
            'output': {'path': str(args.output.resolve()), 'bytes': len(output), 'sha256': sha(output), 'titles': len(profiles) + 1},
            'custom_profile': {'title': TITLE, 'bytes': len(custom), 'sha256': sha(custom),
                               'module_nid': f'{args.module_nid:08x}', 'offset': f'{args.offset:08x}',
                               'thumb': 1, 'register': 0, 'encoding': 'UTF8', 'app_ver': '0001',
                               'read': 0, 'filter': 0, 'padding': 0, 'signature': signature.hex()},
            'unchanged_profiles': {title: {'bytes': len(blob), 'sha256': sha(blob)} for title, blob in sorted(profiles.items())},
            'existing_blobs_byte_identical': True,
            'checks': ['all base index rows, profile bounds, revisions, checksums and bounded filter programs validated',
                       'duplicate custom title refused', 'sorted extended archive reparsed', 'all existing profile blobs compared byte-for-byte'],
            'runtime_gates': ['title', 'APP_VER when readable', 'module NID', 'code range/alignment', 'instruction signature', 'taiHEN installation'],
            'limitations': ['No authenticity/signature is added by this tool.',
                            'Full executable SHA256 is not checked by API57 verified-site installation.',
                            'Changing an existing custom recipe needs its learned-cache provenance handled separately.'],
        }
        if args.seg0: manifest['segment0'] = {'path': str(args.seg0.resolve()), 'bytes': len(code), 'sha256': sha(code), 'signature_matches': True}
        if args.game_self_sha256:
            manifest['target_self'] = {'sha256': args.game_self_sha256.lower(), 'source': 'caller-supplied independent verification; not recomputed by this tool'}
        atomic_write(args.output, output)
        atomic_write(args.manifest, (json.dumps(manifest, indent=2) + '\n').encode())
        print(f'{len(profiles)} unchanged profiles + {TITLE}: {len(output)} bytes, SHA256 {sha(output)}')
    except (OSError, ValueError) as error:
        parser.exit(2, f'Profile build refused: {error}\n')


if __name__ == '__main__': main()
