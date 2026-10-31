#!/usr/bin/env python3
"""Regress the four-layer e+ NPC crash with the production animation code."""
from pathlib import Path
import os
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def main():
    with tempfile.TemporaryDirectory(prefix='eplus-animation-') as directory:
        work = Path(directory)
        flags = ['-m32', '-malign-double', '-std=c11', '-O1', '-g', '-DTARGET_PC', '-DVERSION=1',
                 '-DF3DEX_GBI_2', '-D_LANGUAGE_C', '-ffunction-sections', '-fdata-sections',
                 '-fsanitize=address,undefined', '-fno-omit-frame-pointer', '-fno-pie', '-no-pie',
                 '-I'+str(ROOT/'include'), '-I'+str(ROOT/'pc/include'), '-I'+str(ROOT)]
        harness = ROOT/'tools/tests/eplus_animation_combine_test.c'
        original = (ROOT/'src/c_keyframe.c').read_text()
        marker = 'cKF_SkeletonInfo_R_combine_work_c* work_tbl[4];'
        assert original.count(marker) == 2
        env = os.environ.copy()
        env['ASAN_OPTIONS'] = 'detect_leaks=0'
        for name, text in [('fixed', original), ('old-overflow', original.replace(marker, marker.replace('[4]', '[3]')))]:
            source = work/(name+'.c'); source.write_text(text)
            executable = work/name
            result = subprocess.run(['cc', *flags, str(source), str(harness), '-Wl,--gc-sections', '-lm', '-o', str(executable)], capture_output=True, text=True)
            if result.returncode:
                raise RuntimeError(result.stdout+result.stderr)
            result = subprocess.run([str(executable)], env=env, capture_output=True, text=True)
            if name == 'fixed':
                assert result.returncode == 0, result.stdout+result.stderr
                print(result.stdout.strip())
            else:
                assert result.returncode != 0 and 'stack-buffer-overflow' in result.stderr, result.stdout+result.stderr
                print('Original three-slot helpers reproduce an ASan stack-buffer-overflow with four layers.')


if __name__ == '__main__':
    main()
