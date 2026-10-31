#!/usr/bin/env python3
"""Host checks for e+ image decoding, unambiguous bindings, and C load bounds."""
import importlib.util
import json
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('eplus_assets', ROOT / 'pc/tools/gen_runtime_assets.py')
assets_module = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = assets_module
spec.loader.exec_module(assets_module)


class Yaz0Tests(unittest.TestCase):
    def test_literal(self):
        stream = b'Yaz0' + struct.pack('>I', 4) + bytes(8) + b'\xF0test'
        self.assertEqual(assets_module.yaz0_decode(stream), b'test')

    def test_truncated_literal(self):
        stream = b'Yaz0' + struct.pack('>I', 4) + bytes(8) + b'\xF0tes'
        with self.assertRaisesRegex(ValueError, 'Truncated'):
            assets_module.yaz0_decode(stream)

    def test_invalid_backreference(self):
        stream = b'Yaz0' + struct.pack('>I', 4) + bytes(8) + b'\x00\x10\x00'
        with self.assertRaisesRegex(ValueError, 'backreference'):
            assets_module.yaz0_decode(stream)

    def test_allocation_bound(self):
        with self.assertRaisesRegex(ValueError, 'allocation'):
            assets_module.yaz0_decode(b'Yaz0' + struct.pack('>I', 0xFFFFFFFF) + bytes(8))


@unittest.skipUnless((ROOT / 'orig/GAEJ01_01/sys/main.dol').exists(), 'private Rev1 originals not present')
class BindingTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.assets = assets_module.Assets()  # Checks all five original SHA-1s.

    def test_all_japanese_glyph_banks(self):
        for number in range(1, 4):
            name = 'FONT_tex_font' + str(number)
            symbol = self.assets.resolve('assets/forestd/FONT_tex/' + name + '.inc', name,
                                         ROOT / 'src/data/always/FONT_tex.c')
            self.assertEqual((symbol.module, symbol.section, symbol.size), ('forestd', 'data', 0x18000))

    def test_same_name_different_palettes_are_not_guessed(self):
        with self.assertRaisesRegex(ValueError, 'locations'):
            self.assets.resolve('assets/unknown.inc', 'rom_shop4_1_floor_tex_pal', ROOT / 'src/unknown.c')

    def test_explicit_section_address_disambiguates(self):
        symbol = self.assets.resolve('assets/forestd/rom_shop4_1_floor/rom_shop4_1_floor_tex_pal.inc',
                                     'rom_shop4_1_floor_tex_pal', ROOT / 'src/unknown.c')
        self.assertEqual((symbol.module, symbol.address, symbol.size), ('forestd', 0x661220, 0x20))

    def test_all_data_only_module_sections_are_present(self):
        for name in ('forestd', 'foresti', 'foresto'):
            self.assertEqual(self.assets.images[name].sections['data'][0], 0x180)

    def test_japanese_diagnostic_font_location(self):
        symbol, = self.assets.images['static'].symbols['JUTResFONT_Ascfont_fix12']
        self.assertEqual((symbol.offset, symbol.size), (0xD0520, 0x4160))

    def test_byte_backed_dolphin_palettes_keep_native_colour_values(self):
        entries, problems = assets_module.scan(self.assets)
        self.assertEqual(problems, [])
        by_name = {entry['match']['name']: entry for entry in entries}
        # The transparent tree colour must remain 0x0444 (alpha zero), not
        # 0x4404 (visible purple). These are real Rev1 palette bytes.
        for name, expected in [('mFM_obj_tree_01_pal_dol', 0x0444),
                               ('mFM_obj_gold_01_pal_dol', 0x0444),
                               ('hnw_face', 0x8000)]:
            entry = by_name[name]
            self.assertEqual(entry['type'], 'u16')
            symbol = entry['symbol']
            raw = self.assets.images[symbol.module].data[symbol.offset:symbol.offset + symbol.size]
            swapped = b''.join(raw[i:i + 2][::-1] for i in range(0, len(raw), 2))
            self.assertEqual(struct.unpack_from('<H', swapped)[0], expected)
            self.assertNotEqual(struct.unpack_from('<H', raw)[0], expected)

    def test_native_pointer_tables_win_over_obsolete_raw_storage(self):
        overrides = json.loads((ROOT / '.runtime/native-data-initializers.json').read_text())
        self.assertEqual(overrides['data_fdd']['type'], 'mFM_field_data_c')
        self.assertEqual(overrides['data_fdd']['original_bytes'], 0x21F4)
        runtime = (ROOT / 'pc/src/pc_assets.c').read_text()
        self.assertNotIn('"assets/forestd/data_fdd/data_fdd.bin"', runtime)
        for name in ('data_fdd', 'mSP_binsen_list', 'mSP_carpet_list', 'mSP_cloth_list', 'mSP_ftr_list', 'mSP_wall_list'):
            self.assertIn(name, overrides)
            self.assertNotRegex(runtime, r'(?m)^u8 ' + name + r'\[')
        self.assertEqual(overrides['mSP_binsen_list']['type'], 'mActor_name_t*')

    def test_original_town_combinations_have_native_count_and_ids(self):
        entries, problems = assets_module.scan(self.assets)
        self.assertEqual(problems, [])
        by_name = {entry['match']['name']: entry for entry in entries}
        count = by_name['data_combi_table_number']
        table = by_name['data_combi_table']
        self.assertEqual(assets_module.asset_swap(count), 3)
        self.assertEqual(assets_module.asset_swap(table), 4)
        def original(entry):
            symbol = entry['symbol']
            return self.assets.images[symbol.module].data[symbol.offset:symbol.offset + symbol.size]
        raw_count, raw_table = original(count), original(table)
        self.assertEqual(struct.unpack('>I', raw_count)[0], 369)
        # This is the count from the console crash, before native conversion.
        self.assertEqual(struct.unpack('<I', raw_count)[0], 1895890944)
        self.assertEqual(len(raw_table), 369 * 6)
        for at in range(0, len(raw_table), 6):
            raw = raw_table[at:at + 6]
            native = raw[:2][::-1] + raw[2:4][::-1] + raw[4:]
            self.assertEqual(struct.unpack('<HHBB', native), struct.unpack('>HHBB', raw))
        registry = (ROOT / 'pc/src/pc_assets.c').read_text()
        self.assertIn('data_combi_table_number, 0x4, 0x133A08, 2, 3}', registry)
        self.assertIn('data_combi_table, 0x8A6, 0x133160, 2, 4}', registry)


class LoaderTests(unittest.TestCase):
    def test_compiled_loader_bounds_and_endian_conversions(self):
        with tempfile.TemporaryDirectory(prefix='eplus-assets-') as directory:
            temporary = Path(directory)
            include = temporary / 'include'
            (include / 'PR').mkdir(parents=True)
            (include / 'types.h').write_text(
                '#ifndef TEST_TYPES_H\n#define TEST_TYPES_H\n#include <stdint.h>\n'
                'typedef uint8_t u8;typedef uint16_t u16;typedef uint32_t u32;'
                'typedef int8_t s8;typedef int16_t s16;typedef int32_t s32;\n'
                '#define ATTRIBUTE_ALIGN(n) __attribute__((aligned(n)))\n#endif\n')
            (include / 'PR/gbi.h').write_text(
                '#ifndef TEST_GBI_H\n#define TEST_GBI_H\n'
                'typedef struct { unsigned char bytes[16]; } Vtx;\n#endif\n')
            executable = temporary / 'loader-test'
            # GCC's ASan global registration otherwise retains the unused full
            # game registry. Stack/heap ASan and UBSan checks remain enabled.
            command = [os.environ.get('CC', 'gcc'), '-DTARGET_PC', '-O1', '-g',
                       '-fsanitize=address,undefined', '--param=asan-globals=0',
                       '-ffunction-sections', '-fdata-sections', '-I' + str(include),
                       '-I' + str(ROOT / 'pc/include'), str(ROOT / 'pc/tests/runtime_assets_test.c'),
                       '-Wl,--gc-sections', '-o', str(executable)]
            result = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, '\n'.join(result.stderr.splitlines()[-20:]))
            result = subprocess.run([str(executable)], capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == '__main__':
    unittest.main()
