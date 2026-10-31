#!/usr/bin/env python3
"""Validate a custom data-only archive against the exact installed Rubi sources."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('eplus_profile_builder', ROOT / 'tools/build_eplus_hook_profile.py')
builder = importlib.util.module_from_spec(spec); spec.loader.exec_module(builder)


def revision(source):
    block = (source / 'cmake/HookRevision.cmake').read_text().split('set(inputs', 1)[1].split(')', 1)[0]
    text = ''.join(f'{path}:{hashlib.sha256((source / path).read_bytes()).hexdigest()}\n' for path in block.split())
    return hashlib.sha256(text.encode()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--archive', type=Path, required=True)
    parser.add_argument('--seg0', type=Path, required=True)
    parser.add_argument('--rubi-source', type=Path, required=True)
    parser.add_argument('--worker-revision', required=True)
    parser.add_argument('--report', type=Path, required=True)
    args = parser.parse_args()
    require = builder.require
    require(revision(args.rubi_source) == args.worker_revision, 'Rubi source differs from installed worker revision')
    expected_revision = bytes.fromhex(args.worker_revision)
    base_bytes, archive_bytes = args.base.read_bytes(), args.archive.read_bytes()
    before = builder.read_archive(base_bytes, expected_revision)
    after = builder.read_archive(archive_bytes, expected_revision)
    require(set(after) == set(before) | {builder.TITLE}, 'extension changed the title set')
    require(all(before[title] == after[title] for title in before), 'existing title blob changed')
    custom = after[builder.TITLE]
    nid, offset = struct.unpack_from('<II', custom, 72)
    signature = custom[88:88 + custom[87]]
    rebuilt, _, _ = builder.extend(base_bytes, nid, offset, signature, expected_revision)
    require(rebuilt == archive_bytes, 'extension is not reproducible')
    cases = []

    def refused(name, function):
        try: function()
        except builder.ProfileError: cases.append(name)
        else: raise AssertionError('Accepted malformed input: ' + name)

    refused('duplicate custom title', lambda: builder.extend(archive_bytes, nid, offset, signature, expected_revision))
    refused('wrong worker definition', lambda: builder.read_archive(base_bytes, bytes(32)))
    refused('odd Thumb offset', lambda: builder.make_profile(nid, offset + 1, signature, expected_revision))
    refused('short signature', lambda: builder.make_profile(nid, offset, bytes(7), expected_revision))
    refused('long signature', lambda: builder.make_profile(nid, offset, bytes(17), expected_revision))
    refused('unaligned Thumb patch needs12 signature bytes', lambda: builder.make_profile(nid, offset + 2, bytes(8), expected_revision))
    refused('short worker revision', lambda: builder.make_profile(nid, offset, signature, bytes(31)))
    for name, at, value in [('archive magic', 0, 0), ('archive reserved', 12, 1), ('lowercase title', 16, ord('a')),
                             ('row reserved', 25, 1)]:
        bad = bytearray(base_bytes); bad[at] = value
        refused(name, lambda bad=bad: builder.read_archive(bad, expected_revision))
    for name, at, value in [('excessive title count', 8, 0xFFFFFFFF), ('row offset in index', 28, 0),
                             ('excessive profile size', 32, 0xFFFFFFFF)]:
        bad = bytearray(base_bytes); struct.pack_into('<I', bad, at, value)
        refused(name, lambda bad=bad: builder.read_archive(bad, expected_revision))
    refused('truncated archive index', lambda: builder.read_archive(base_bytes[:20], expected_revision))
    for name, at, value in [('profile reserved', 17, 1), ('profile string count zero', 64, 0),
                            ('verified Thumb flag', 84, 2), ('verified register', 85, 16),
                            ('verified encoding zero', 86, 0), ('verified short signature', 87, 7),
                            ('absent verified filter', 104, 1), ('unknown verified read', 105, 5)]:
        bad = bytearray(custom); bad[at] = value
        struct.pack_into('<I', bad, 68, builder.checksum(bad[72:]))
        refused(name, lambda bad=bad: builder.validate_profile(bad, builder.TITLE, expected_revision))
    for name, at in [('profile revision mismatch', 20), ('bad payload checksum', 88)]:
        bad = bytearray(custom); bad[at] ^= 1
        refused(name, lambda bad=bad: builder.validate_profile(bad, builder.TITLE, expected_revision))
    for cut in (0, 16, 71, 72, 108):
        refused(f'profile truncated at{cut}', lambda cut=cut: builder.validate_profile(custom[:cut], builder.TITLE, expected_revision))
    # Exercise program validation after recomputing a valid corruption checksum.
    rich = next((title, blob) for title, blob in before.items() if builder.u16(blob, 60))
    title, blob = rich
    bad = bytearray(blob)
    ops = 72 + 18 * builder.u16(bad, 56) + 36 * builder.u16(bad, 58) + 4 * builder.u16(bad, 60)
    bad[ops] = 255; struct.pack_into('<I', bad, 68, builder.checksum(bad[72:]))
    refused('unknown filter opcode with valid checksum', lambda: builder.validate_profile(bad, title, expected_revision))

    with tempfile.TemporaryDirectory(prefix='eplus-hook-profile-host-') as temporary:
        executable = Path(temporary) / 'profile-test'
        source = args.rubi_source.resolve()
        command = ['gcc', '-std=c99', '-O1', '-g', '-fsanitize=address,undefined', '-fno-omit-frame-pointer',
                   '-DVJO_HOST=1', '-DVJO_EXTERNAL_HOOK_PROFILES=1',
                   '-DVJO_HOOK_DEFINITION_SHA256="' + args.worker_revision + '"',
                   '-I' + str(source / 'core'), '-I' + str(source / 'include'),
                   str(ROOT / 'tools/tests/eplus_hook_profile_test.c'),
                   *[str(source / 'core' / filename) for filename in
                     ('hook_profile.c', 'hook_profile_file.c', 'hook_place.c', 'hook_select.c')], '-o', str(executable)]
        built = subprocess.run(command, capture_output=True, text=True)
        require(built.returncode == 0, built.stdout + built.stderr)
        result = subprocess.run([str(executable), str(args.archive.resolve()), str(args.seg0.resolve()), f'{nid:08x}'],
                                capture_output=True, text=True)
        require(result.returncode == 0, result.stdout + result.stderr)
    report = {'status': 'passed', 'source_revision': args.worker_revision, 'source': str(args.rubi_source.resolve()),
              'base_sha256': builder.sha(base_bytes), 'archive_sha256': builder.sha(archive_bytes),
              'existing_blobs_byte_identical': len(before), 'titles': len(after), 'custom_profile_bytes': len(custom),
              'reproducible': True, 'malformed_input_refusals': cases, 'sanitizers': ['address', 'undefined'],
              'real_source_host_proof': result.stdout.strip(),
              'scope': 'Host parser, placement and selector evidence; does not claim physical hook execution or overlay behavior.'}
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps(report, indent=2) + '\n')
    print(f'{len(before)} unchanged blobs; {len(cases)} malformed-input cases refused; exact Rubi sources and actual r4 segment: PASS')
    print(result.stdout.strip())


if __name__ == '__main__': main()
