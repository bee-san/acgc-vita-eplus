#!/usr/bin/env python3
"""Native getter/production-disc extraction proof using private e+ resources."""
import argparse
import hashlib
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'pc/tools'))
from gen_eplus_resources import OPTIONAL, optional_index, render_optional
from gen_runtime_assets import yaz0_decode
sys.path.insert(0, str(ROOT / 'tools'))
from eplus_text_probe import rarc_members


def run(command, **kwargs):
    result = subprocess.run(command, capture_output=True, text=True, **kwargs)
    if result.returncode:
        raise RuntimeError(result.stdout + result.stderr)
    return result.stdout


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--data-dir', type=Path, required=True)
    parser.add_argument('--japanese-iso', type=Path, required=True)
    args = parser.parse_args()
    archives, members = optional_index(args.data_dir)
    assert (ROOT / 'pc/include/eplus_optional_resources.h').read_text() == render_optional(archives, members)
    with tempfile.TemporaryDirectory(prefix='eplus-optional-') as temporary:
        directory = Path(temporary)
        flags = ['-m32', '-malign-double', '-DTARGET_PC', '-DVERSION=1', '-O1', '-g',
                 '-fsanitize=address,undefined', '-I' + str(ROOT / 'include'), '-I' + str(ROOT / 'pc/include')]
        obj = directory / 'disc.o'
        run(['gcc', *flags, '-c', str(ROOT / 'pc/src/pc_disc.c'), '-o', str(obj)])
        exe = directory / 'optional'
        run(['g++', *flags, '-std=c++11', str(ROOT / 'pc/tests/optional_archives_test.cpp'), str(obj), '-o', str(exe)])
        output = directory / 'members'; output.mkdir()
        selected = directory / 'disc'; selected.mkdir()
        (selected / ('selected' + args.japanese_iso.suffix.lower())).symlink_to(args.japanese_iso.resolve())
        print(run([str(exe), str(output)], cwd=selected).strip())
        count = 0
        for filename, names in OPTIONAL:
            expected = rarc_members(yaz0_decode((args.data_dir / filename).read_bytes()))
            for name in names:
                actual = (output / name).read_bytes()
                assert actual == expected[name], name + ' payload changed'
                print(f'{name}: {len(actual)} bytes SHA256 {hashlib.sha256(actual).hexdigest()}')
                count += 1
        assert count == 15


if __name__ == '__main__': main()
