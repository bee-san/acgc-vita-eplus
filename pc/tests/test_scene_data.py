#!/usr/bin/env python3
"""Compile actual ARM-layout scene loader on host and check original JP data."""
import argparse
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'pc/tools'))
from compare_eplus_rel_data import Originals
from gen_eplus_scene_data import SceneData


def run(command, **kwargs):
    result = subprocess.run(command, capture_output=True, text=True, **kwargs)
    if result.returncode: raise RuntimeError(result.stdout + result.stderr)
    return result.stdout


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--japanese-iso', type=Path, required=True)
    args = parser.parse_args()
    report = json.loads((ROOT / '.runtime/eplus-scene-data.json').read_text())
    originals = Originals(ROOT, 'GAEJ01_01', ROOT / '.runtime/scene-originals')
    # Conflicting semantic field interpretations and malformed extents must fail.
    test = SceneData.__new__(SceneData)
    test.permutations = {'test': bytearray(32)}
    test.mark('test', 0, 4, 4)
    test.mark('test', 0, 4, 4)  # Repeated references are converted only once.
    for offset, size, unit in ((0, 2, 2), (1, 4, 4), (30, 4, 2), (0, 3, 2)):
        try: test.mark('test', offset, size, unit)
        except ValueError: pass
        else: raise AssertionError('Invalid or overlapping scene field was accepted')

    with tempfile.TemporaryDirectory(prefix='eplus-scene-data-') as temporary:
        directory = Path(temporary)
        lines = ['#include <assert.h>', '#include <stdio.h>', '#include <stdlib.h>', '#include <string.h>',
                 '#include <stdint.h>', '#include "c_keyframe.h"', '#include "evw_anime.h"',
                 '#include "pc_disc.h"', '#include "' + str(ROOT / 'pc/src/pc_assets.c') + '"',
                 'int g_pc_verbose = 0;',
                 '_Static_assert(sizeof(void*) == 4 && sizeof(cKF_Joint_R_c) == 12 && offsetof(cKF_Joint_R_c, translation) == 6, "joint ABI");',
                 '_Static_assert(sizeof(cKF_Skeleton_R_c) == 8 && offsetof(cKF_Skeleton_R_c, joint_table) == 4, "skeleton ABI");',
                 '_Static_assert(sizeof(cKF_Animation_R_c) == 20 && offsetof(cKF_Animation_R_c, frames) == 18, "animation ABI");',
                 '_Static_assert(sizeof(EVW_ANIME_DATA) == 8 && sizeof(EVW_ANIME_SCROLL) == 4, "EVW ABI");']
        native = []
        for name, index in report['native_targets'].items():
            candidates = originals.symbols[name]
            assert len(candidates) == 1, name
            symbol, = candidates
            lines.append(f'u8 {name}[{symbol.size + 16}] __attribute__((aligned(32)));')
            native.append((name, symbol.size))
        lines += ['static struct { u8* data; u32 size; } native_canaries[] = {']
        lines += [f'{{ {name}, {size + 16} }},' for name, size in native]
        lines += ['};']
        for index, name in enumerate(report['aliases_by_name']):
            lines.append(f'extern u8 test_alias_{index}[] __asm__("{name}");')
        lines += ['static struct { u8* address; u32 module, offset, size; } test_aliases[] = {']
        for index, item in enumerate(report['aliases_by_name'].values()):
            module = ('foresti', 'foresto', 'forestd').index(item['module'])
            lines.append(f'{{ test_alias_{index}, {module}, {item["address"]}, {item["size"]} }},')
        lines += ['};', (ROOT / 'pc/tests/scene_data_test_body.c_inc').read_text()]
        source = directory / 'scene.c'; source.write_text('\n'.join(lines))
        flags = ['-m32', '-malign-double', '-DTARGET_PC', '-DVERSION=1', '-DF3DEX_GBI_2', '-D_LANGUAGE_C',
                 '-O1', '-g', '-fsanitize=address,undefined', '--param=asan-globals=0',
                 '-ffunction-sections', '-fdata-sections', '-I' + str(ROOT / 'include'), '-I' + str(ROOT / 'pc/include')]
        disc = directory / 'disc.o'
        run(['gcc', *flags, '-c', str(ROOT / 'pc/src/pc_disc.c'), '-o', str(disc)])
        executable = directory / 'scene'
        run(['gcc', *flags, str(source), str(disc), '-Wl,--gc-sections', '-no-pie', '-o', str(executable)])
        selected = directory / 'disc'; selected.mkdir()
        (selected / ('selected' + args.japanese_iso.suffix.lower())).symlink_to(args.japanese_iso.resolve())
        print(run([str(executable)], cwd=selected).strip())
        print(f'{report["roots"]} genuine JP root aliases and exact native record ABI checks passed.')


if __name__ == '__main__': main()
