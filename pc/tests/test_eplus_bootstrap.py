#!/usr/bin/env python3
"""Check real e+ archive metadata and compiled startup commands off-device."""
import argparse
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'pc/tools'))
from gen_eplus_resources import resource_index, render
from gen_runtime_assets import Assets


def run(command):
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(result.stdout + result.stderr)
    return result.stdout


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--data-dir', type=Path, required=True)
    args = parser.parse_args()
    index = resource_index(args.data_dir)
    assert len(index) == 80
    assert render(index) == (ROOT / 'pc/include/eplus_resources.h').read_text()
    expected_routes = [0] * 4 + [1] * 64 + [2] * 2 + [3] * 10
    assert [item[2] for item in index] == expected_routes
    source = (ROOT / 'src/static/jsyswrap.cpp').read_text()
    images = Assets()
    dol = images.images['static']
    with tempfile.TemporaryDirectory(prefix='eplus-bootstrap-') as temporary:
        directory = Path(temporary)
        block = source[source.index('/* The order and routes'):source.index('extern void JW_Init() {')]
        block = block.replace('#include "jsyswrap_eplus_archives.c_inc"', '')
        (directory / 'jsyswrap_resource_functions.inc').write_text(block)
        block = source[source.index('extern void JW_Init2() {'):source.index('extern void JW_Cleanup() {')]
        (directory / 'jsyswrap_mount_functions.inc').write_text(block)
        boot_source = (ROOT / 'src/static/boot.c').read_text()
        block = boot_source[boot_source.index('void ReloadLink_module_IorO('):]
        block = block[:block.index('\n/**')]
        (directory / 'boot_scene_selection.inc').write_text(block)
        executable = directory / 'routes'
        run(['g++', '-std=c++11', '-DTARGET_PC', '-fsanitize=address,undefined', '-g',
             '-I' + str(directory), '-I' + str(ROOT / 'pc/include'),
             str(ROOT / 'pc/tests/archive_routes_test.cpp'), '-o', str(executable)])
        print(run([str(executable)]).strip())

        names = ('viewport', 'projection', 'lookat', 'default_model_scale', 'logo_model_scale',
                 'logo_nin1_tex', 'logo_nin2_tex', 'logo_nin_v')
        (directory / 'eplus_original_addresses.h').write_text('\n'.join(
            f'#define EPLUS_ORIG_{name} 0x{dol.symbols[name][0].address:X}u' for name in names))
        executable = directory / 'metadata'
        run(['gcc', '-m32', '-malign-double', '-std=gnu11', '-DTARGET_PC', '-DVERSION=1',
             '-DF3DEX_GBI_2', '-D_LANGUAGE_C', '-Dnullptr=NULL', '-ffunction-sections', '-fdata-sections',
             '-I' + str(directory), '-I' + str(ROOT / 'include'), '-I' + str(ROOT / 'pc/include'),
             str(ROOT / 'pc/tests/bootstrap_metadata_test.c'), '-Wl,--gc-sections', '-no-pie', '-o', str(executable)])
        count = 0
        for line in run([str(executable)]).splitlines():
            name, *words = line.split()
            symbol, = dol.symbols[name]
            actual = b''.join(struct.pack('>I', int(word, 16)) for word in words)
            expected = dol.data[symbol.offset:symbol.offset + symbol.size]
            assert actual == expected, f'{name} differs from genuine e+ startup metadata'
            count += 1
        assert count == 7
        for name, size in [('logo_nin1_tex', 0x1000), ('logo_nin2_tex', 0x1000), ('nintendo_hi_0', 0x9900)]:
            symbol = images.resolve('assets/bootdata/' + name + '.inc', name, ROOT / 'src/static/boot.c')
            assert symbol.module == 'static' and symbol.size == size
        print('Seven compiled startup matrices/display lists match the genuine Rev1 DOL exactly.')


if __name__ == '__main__':
    main()
