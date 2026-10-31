#!/usr/bin/env python3
"""Sanitizer checks for actual-disc actor tables and fixed-length e+ saved text."""

import json
from pathlib import Path
import re
import subprocess
import tempfile

from eplus_field_copy_test import function


ROOT = Path(__file__).resolve().parents[2]


def main():
    field = (ROOT / 'src/data/field/field_data.c').read_text()
    font = (ROOT / 'src/game/m_font.c').read_text()
    initializer = function(field, 'mFM_InitActableEndian')
    tables = dict((name, int(size, 16)) for name, size in
                  re.findall(r'\{\s*(\w+_actable),\s*(0x[0-9A-Fa-f]+)\s*\}', initializer))
    assets = {x['name']: x for x in json.loads((ROOT / '.runtime/eplus-runtime-assets.json').read_text())['assets']
              if x['name'].endswith('_actable')}
    assert set(tables) == set(assets) and len(tables) == 38
    original = (ROOT / 'orig/GAEJ01_01/files/forestd.rel').read_bytes()
    declarations, loads, checks = [], [], []
    for name, size in tables.items():
        entry = assets[name]
        assert entry['module'] == 'forestd' and size == entry['bytes'] and size % 24 == 0
        data = original[entry['offset']:entry['offset'] + size]
        assert len(data) == size and data[-24:-22] == b'\xff\xff'
        declarations += [f'static mFM_move_actor_data_c {name}[{size // 24}];',
                         f'static const u8 original_{name}[] = {{' + ','.join(str(x) for x in data) + '};']
        loads.append(f'memcpy({name}, original_{name}, {size});')
        checks.append(f'check({name}, original_{name}, {size});')
    prelude = r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "charmap.h"
typedef uint8_t u8; typedef uint16_t u16; typedef int16_t s16; typedef uint32_t u32;
#define TRUE 1
typedef struct {
    u16 name_id; int32_t block_x,block_z; u8 ut_x,ut_z; int8_t npc_info_idx; s16 arg; u32 desired_block_kind;
} mFM_move_actor_data_c;
_Static_assert(sizeof(mFM_move_actor_data_c)==24,"record size");
_Static_assert(offsetof(mFM_move_actor_data_c,arg)==16,"argument offset");
static unsigned records;
static void check(mFM_move_actor_data_c* table,const u8* original,unsigned size) {
    for(unsigned offset=0;offset<size;offset+=24) {
        mFM_move_actor_data_c* record=table+offset/24;
        const u8* p=original+offset;
        assert(record->name_id==((unsigned)p[0]<<8|p[1]));
        assert(record->block_x==(int32_t)((u32)p[4]<<24|(u32)p[5]<<16|(u32)p[6]<<8|p[7]));
        assert(record->block_z==(int32_t)((u32)p[8]<<24|(u32)p[9]<<16|(u32)p[10]<<8|p[11]));
        assert(record->ut_x==p[12] && record->ut_z==p[13] && record->npc_info_idx==(int8_t)p[14]);
        assert(record->arg==(s16)((unsigned)p[16]<<8|p[17]));
        assert(record->desired_block_kind==((u32)p[20]<<24|(u32)p[21]<<16|(u32)p[22]<<8|p[23]));
        const u8* native=(const u8*)record;
        assert(native[2]==p[2] && native[3]==p[3] && native[15]==p[15] && native[18]==p[18] && native[19]==p[19]);
        records++;
    }
}
'''
    functions = [function(field, name) for name in ['mFM_ReadActable16', 'mFM_ReadActable32', 'mFM_DecodeActable']]
    functions += [initializer, function(font, 'mFont_char_save_data_check_unshort'), function(font, 'mFont_clean_save_text')]
    tests = '\n'.join(['int main(void) {', *loads, 'mFM_InitActableEndian();', *checks,
                       'records=0; mFM_InitActableEndian();', *checks, r'''
    assert(records==125);
    u8 bytes[258]; bytes[0]=42; bytes[257]=43;
    for(unsigned i=0;i<256;i++) bytes[i+1]=i;
    mFont_clean_save_text(bytes+1,256);
    assert(bytes[0]==42 && bytes[257]==43);
    for(unsigned i=0;i<256;i++) {
        assert(bytes[i+1]==((i==CHAR_CONTROL_CODE || i==CHAR_MESSAGE_TAG)?CHAR_PP_032:i));
    }
    assert(bytes[1]==0); /* あ survives; zero never terminates the scan. */
    assert(bytes[256]==255); /* ぽ at the other end of the fixed-length field. */
    mFont_clean_save_text(NULL,4);
    mFont_clean_save_text(bytes,0); mFont_clean_save_text(bytes,-1);
    puts("38 actual-disc actables/125 records decoded; repeat initialization unchanged; all256 saved-text bytes checked (zero preserved, only7F/80 replaced)");
    return 0;
}'''])
    with tempfile.TemporaryDirectory(prefix='eplus-actable-') as directory:
        work = Path(directory)
        (work / 'test.c').write_text('\n'.join([prelude, *declarations, *functions, tests]))
        subprocess.run(['cc', '-std=c11', '-O1', '-g', '-fsanitize=address,undefined', '-fno-omit-frame-pointer',
                        '-I'+str(ROOT / 'include'), str(work / 'test.c'), '-o', str(work / 'test')], check=True)
        subprocess.run([str(work / 'test')], check=True)


if __name__ == '__main__':
    main()
