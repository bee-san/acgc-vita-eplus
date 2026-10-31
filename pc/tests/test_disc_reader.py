#!/usr/bin/env python3
"""Exercise the production C reader against supplied private Japanese/USA ISOs."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import yaml

ROOT = Path(__file__).resolve().parents[2]


def checked(command, **kwargs):
    result = subprocess.run(command, capture_output=True, text=True, **kwargs)
    if result.returncode:
        raise RuntimeError(f'Command exited {result.returncode}: {command}\n' +
                           '\n'.join((result.stdout + result.stderr).splitlines()[-30:]))
    return result.stdout + result.stderr


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--japanese-iso', type=Path, required=True)
    parser.add_argument('--usa-iso', type=Path, required=True)
    parser.add_argument('--report', type=Path, default=ROOT / '.runtime/disc-reader-test.json')
    args = parser.parse_args()
    config = yaml.safe_load((ROOT / 'config/GAEJ01_01/config.yml').read_text())
    expected = {'main.dol': config['hash']}
    expected.update({Path(module['object']).name: module['hash'] for module in config['modules']})
    with tempfile.TemporaryDirectory(prefix='eplus-disc-reader-') as directory:
        temporary = Path(directory)
        binary = temporary / 'disc-reader'
        build_output = checked(['gcc', '-m32', '-malign-double', '-DTARGET_PC', '-DVERSION=1',
                                '-O1', '-g', '-fsanitize=address,undefined', '-I' + str(ROOT / 'include'),
                                '-I' + str(ROOT / 'pc/include'), str(ROOT / 'pc/tests/disc_reader_test.c'),
                                '-o', str(binary)])
        output = temporary / 'extracted'; output.mkdir()
        japanese = temporary / 'japanese'; japanese.mkdir()
        (japanese / ('selected' + args.japanese_iso.suffix.lower())).symlink_to(args.japanese_iso.resolve())
        extraction_output = checked([str(binary), '--extract', str(output)], cwd=japanese)
        records = []
        for name, sha1 in expected.items():
            data = (output / name).read_bytes()
            actual = hashlib.sha1(data).hexdigest()
            if actual != sha1:
                raise RuntimeError(f'{name}: native extraction SHA-1 {actual} != config {sha1}')
            records.append({'name': name, 'bytes': len(data), 'sha1': actual,
                            'sha256': hashlib.sha256(data).hexdigest(), 'matches_config': True})
        usa = temporary / 'usa'; usa.mkdir()
        (usa / 'Animal Crossing (USA).iso').symlink_to(args.usa_iso.resolve())
        rejection_output = checked([str(binary), '--reject'], cwd=usa)
        report = {'version': 'GAEJ01_01', 'native_abi': 'gcc -m32 -malign-double',
                  'sanitizers': ['address', 'undefined'], 'extracts': records,
                  'usa_rejected': True, 'yaz0_malformed_tests_passed': True,
                  'build_output': build_output, 'extraction_output': extraction_output,
                  'rejection_output': rejection_output}
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2) + '\n')
        print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
