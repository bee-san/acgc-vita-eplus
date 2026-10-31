#!/usr/bin/env python3
"""Exercise exact dialogue renderer functions, producer and Rubi's real decoder.

Graphics/audio/platform calls are bounded host mocks. Font/message functions are
extracted verbatim from the working tree; no game or hardware execution is claimed.
"""

import argparse
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from eplus_text_probe import Bmg, charmap, control_sizes, rarc_members, tokens
from eplus_field_copy_test import function
from generate_eplus_dialogue_map import generate


def typedef(source, name):
    match = re.search(r'typedef struct ' + name + r'\s*\{[\s\S]*?\}\s*\w+;', source)
    if not match:
        raise ValueError(name)
    return match.group()


PRELUDE = r'''
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pc_ac_dialogue.h"
#include "hook_text.h"
#include "hook_place.h"
typedef uint8_t u8; typedef int8_t s8; typedef uint16_t u16; typedef int16_t s16;
typedef uint32_t u32; typedef float f32;
typedef struct { float x, y; } xy_t;
typedef struct { u8 r,g,b,a; } rgba_t;
typedef int Gfx; typedef struct { int unused; } GRAPH; typedef struct { GRAPH* graph; } GAME;
#define TRUE 1
#define FALSE 0
#define bzero(p,n) memset((p),0,(n))
#define ARRAY_COUNT(a) (sizeof(a)/sizeof(*(a)))
#define rgba_t_move(a,b) (*(a)=*(b))
#define OPEN_DISP(g) ((void)0)
#define CLOSE_DISP(g) ((void)0)
#define NOW_FONT_DISP fixture_gfx
#define SET_FONT_DISP(g) ((void)0)
static Gfx* fixture_gfx;
static int player_level = 5;
static unsigned copies;
static unsigned rendered_glyphs;
char* sceClibStrncpy(char* dst, const char* src, unsigned n) {
    assert(n > 0 && n <= 512 && src[n-1] == 0);
    copies++;
    return strncpy(dst, src, n);
}
static int mFont_GetPlayerKanjiLv(void) { return player_level; }
static void mFont_CurrentScale_push(void) {}
static void mFont_CurrentScale_pop(void) {}
static void mFont_CurrentScale_set(float v) { (void)v; }
static void mFont_CurrentColor_push(void) {}
static void mFont_CurrentColor_pop(void) {}
static void mFont_CurrentColor_set(u32 v) { (void)v; }
static void mFont_gppSetPrimColor(Gfx** g, const rgba_t* c) { (void)g; (void)c; }
static int mFont_CurrentColor_get(rgba_t* c) { (void)c; return 0; }
'''


MOCKS = r'''
typedef void (*mFont_ControlCodeCharFunc)(mFontChar*, Gfx**);
typedef void (*mFont_ControlCodeSentenceFunc)(mFontSentence*, Gfx**);
typedef void (*mFontChar_TagProcFunc)(mFontChar*, Gfx**);
typedef struct { int group,id; mFontChar_TagProcFunc func; } mFontChar_TagProc_c;
typedef void (*mFontSentence_TagProcFunc)(mFontSentence*, Gfx**);
typedef struct { int group,id; mFontSentence_TagProcFunc func; } mFontSentence_TagProc_c;
static void mFontChar_total_scale_reset(mFontChar* c, mFontSentence* s) { (void)c; (void)s; }
static void mFontChar_gppDraw(mFontChar* c, GRAPH* g, Gfx** gfx) { (void)g; (void)gfx; c->width=1; rendered_glyphs++; }
static void mFontSentence_animal_voice_se(mFontSentence* s) { (void)s; }
static void mFontChar_gppDraw_sentence_restore(mFontChar* c, mFontSentence* s, Gfx** g) { (void)c; (void)s; (void)g; }
static void mFontSentence_gppDraw_before(mFontSentence* s, Gfx** g) { (void)s; (void)g; }
static void mFontSentence_gppDraw_after(mFontSentence* s, Gfx** g) { (void)s; (void)g; }
typedef struct { int data_loaded; struct { u8* data; } text_buf; } mMsg_Data_c;
enum { mMsg_INDEX_HIDE, mMsg_INDEX_APPEAR, mMsg_INDEX_NORMAL, mMsg_INDEX_CURSOL, mMsg_INDEX_DISAPPEAR };
typedef struct {
    int main_index;
    int data_loaded, draw_flag, end_text_cursor_idx, start_text_cursor_idx, ruby_saved_base_end, ruby_saved_reading_end;
    int voice_sfx_idx, text_lines, choice_window; u32 status_flags; s16 animal_voice_idx; u8 voice_idx;
    float text_scale, center_x, center_y;
    rgba_t font_color[4]; mMsg_Data_c* msg_data;
} mMsg_Window_c;
static void mFont_SetMatrix(GRAPH* g,int mode) { (void)g;(void)mode; }
static void mFont_UnSetMatrix(GRAPH* g,int mode) { (void)g;(void)mode; }
static void mMsg_SetMatrix(mMsg_Window_c* m,GAME* g,int mode) { (void)m;(void)g;(void)mode; }
static void mMsg_UnSetMatrix(void) {}
/* Font calls outside mMsg_draw_font must never contaminate the dialogue. */
static void mMsg_DrawWindowBody(mMsg_Window_c* m,GAME* g,int mode) {
    (void)m;(void)g;(void)mode; pc_ac_dialogue_glyph(0, 99);
}
static void mChoice_Draw(int* c,GAME* g,int mode) {
    (void)c;(void)g;(void)mode; pc_ac_dialogue_glyph(0, 100);
}
'''


TESTS = r'''
static mMsg_Window_c frame_window;
static int frame_state = mMsg_INDEX_NORMAL;
static void frame(u8* data, int start, int end, int lines, int ruby_base, int ruby_reading, int visible) {
    mMsg_Data_c message = {1, {data}};
    GAME game = {0};
    mMsg_Window_c window = {0};
    window.msg_data=&message; window.data_loaded=1; window.draw_flag=visible; window.main_index=frame_state;
    window.start_text_cursor_idx=start; window.end_text_cursor_idx=end;
    window.text_lines=lines; window.text_scale=1;
    window.ruby_saved_base_end=ruby_base; window.ruby_saved_reading_end=ruby_reading;
    rendered_glyphs=0;
    mMsg_Draw_Window(&window,&game);
    frame_window=window;
}
static void exact(const char* expected) {
    if (strcmp(pc_ac_dialogue_current(),expected)) {
        fprintf(stderr,"expected [%s], got [%s]\n",expected,pc_ac_dialogue_current());
        abort();
    }
}
static unsigned read_u32(FILE* f) {
    unsigned char b[4]; assert(fread(b,1,4,f)==4);
    return b[0] | (unsigned)b[1]<<8 | (unsigned)b[2]<<16 | (unsigned)b[3]<<24;
}
int main(int argc,char** argv) {
    assert(argc==2);
    /* Expanded text already contains runtime substitutions. Current cursor and
     * line count, rather than the entire buffer, bound the captured window. */
    u8 dialogue[]={0,1,2,205,3,4,5,205,6,7,8,0x7F,0};
    frame(dialogue,0,2,2,0,0,1); exact("あい");
    unsigned saved_copies=copies;
    frame(dialogue,0,2,2,0,0,1); exact("あい"); assert(copies==saved_copies);
    frame(dialogue,0,7,1,0,0,1); exact("あいう");
    frame(dialogue,0,7,2,0,0,1); exact("あいう\nえおか");
    frame(dialogue,4,10,2,0,0,1); exact("えおか\nきく");
    frame(dialogue,0,2,2,0,0,0); exact("");
    /* r6: typewriter frames publish nothing; the finished page is published once. */
    saved_copies=copies;
    frame_state=mMsg_INDEX_CURSOL; frame(dialogue,0,1,2,0,0,1); exact(""); frame(dialogue,0,2,2,0,0,1); exact("");
    assert(copies==saved_copies);
    frame_state=mMsg_INDEX_NORMAL; frame(dialogue,0,2,2,0,0,1); exact("あい"); assert(copies==saved_copies+1);
    frame(dialogue,0,2,2,0,0,1); assert(copies==saved_copies+1);
    frame_state=mMsg_INDEX_DISAPPEAR; frame(dialogue,0,2,2,0,0,1); exact("あい"); assert(copies==saved_copies+1);
    /* The next page repeats the same text: it is typed again, so it is published again. */
    frame_state=mMsg_INDEX_CURSOL; frame(dialogue,0,1,2,0,0,1);
    frame_state=mMsg_INDEX_NORMAL; frame(dialogue,0,2,2,0,0,1); exact("あい"); assert(copies==saved_copies+2);
    frame(dialogue,0,2,2,0,0,0); exact("");
    saved_copies=copies;
    pc_ac_dialogue_glyph(0,0); assert(copies==saved_copies); exact("");
    /* One selected written form per ruby: 預け or あずけ, never both. */
    u8 ruby[]={0x80,6,1,0,5,10, 0x80,8,255,0,2,1,0,238,118, 8,0x7F,0};
    player_level=5; frame(ruby,0,16,3,0,0,1); exact("預け");
    player_level=-1; frame(ruby,0,16,3,0,0,1); exact("あずけ");
    player_level=5; frame(ruby,0,6,3,8,6,1); exact("預");
    player_level=-1; frame(ruby,0,6,3,8,6,1); exact("あ");
    frame(ruby,0,6,3,8,7,1); exact("あず");
    player_level=5;
    /* Full-capacity writes end at a complete UTF-8 glyph. */
    pc_ac_dialogue_begin();
    for(int i=0;i<600;i++) pc_ac_dialogue_glyph(0,0);
    pc_ac_dialogue_end(PC_AC_DIALOGUE_COMPLETE); assert(strlen(pc_ac_dialogue_current())==510);
    char decoded[2048]; unsigned used;
    assert(vjo_hook_decode(VJO_HOOK_ENC_AUTO,(const uint8_t*)pc_ac_dialogue_current(),510,decoded,sizeof decoded,&used)==510);
    assert(used==VJO_HOOK_ENC_UTF8 && !strcmp(decoded,pc_ac_dialogue_current()));
    assert(vjo_place_text_prefilter((const uint8_t*)pc_ac_dialogue_current(),511));
    pc_ac_dialogue_clear(); exact("");
    FILE* f=fopen(argv[1],"rb"); assert(f);
    unsigned records=read_u32(f), accepted=0, refused=0;
    for(unsigned record=0;record<records;record++) {
        u8 input[2048]; char expected[512];
        unsigned size=read_u32(f); assert(size<sizeof input); assert(fread(input,1,size,f)==size);
        memset(input+size,0,sizeof input-size);
        unsigned text_size=read_u32(f); assert(text_size<sizeof expected); assert(fread(expected,1,text_size,f)==text_size);
        expected[text_size]=0;
        frame(input,0,size,4,0,0,1);
        if(strcmp(pc_ac_dialogue_current(),expected)) {
            fprintf(stderr,"record %u mismatch\n",record); exact(expected);
        }
        unsigned n=strlen(pc_ac_dialogue_current());
        assert(vjo_hook_decode(VJO_HOOK_ENC_AUTO,(const uint8_t*)pc_ac_dialogue_current(),n,decoded,sizeof decoded,&used)==n);
        assert(!strcmp(decoded,pc_ac_dialogue_current()));
        if(n && vjo_place_text_prefilter((const uint8_t*)pc_ac_dialogue_current(),n+1)) {
            assert(!vjo_place_pointer_array((const uint8_t*)pc_ac_dialogue_current(),n));
            accepted++;
        }
        else refused++;
    }
    fclose(f);
    printf("%u real messages rendered/decoded; Rubi prefilter accepted %u, short/ASCII/empty refused %u; visible-window, page, typewriter (complete-page only), repeated-page, ruby, local-clear, unchanged-publication and UTF-8 capacity tests passed\n",records,accepted,refused);
    return 0;
}
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data_dir', type=Path)
    parser.add_argument('--rubi-source', type=Path, required=True)
    args = parser.parse_args()
    assert (ROOT / 'pc/include/pc_ac_dialogue_map.h').read_text() == generate()
    font_h = (ROOT / 'include/m_font.h').read_text()
    font = (ROOT / 'src/game/m_font.c').read_text()
    main_font = (ROOT / 'src/game/m_font_main.c_inc').read_text()
    msg_draw = (ROOT / 'src/game/m_msg_draw_font.c_inc').read_text()
    msg = (ROOT / 'src/game/m_msg.c').read_text()
    enums = '\n'.join(re.findall(r'^enum \{[\s\S]*?^};', font_h, re.M))
    constants = '\n'.join(line for line in font_h.splitlines() if line.startswith('#define mFont_'))
    constants += '\n' + '\n'.join(line for line in (ROOT / 'include/m_msg.h').read_text().splitlines()
                                 if line.startswith('#define mMsg_STATUS_FLAG_'))
    types = '\n'.join(typedef(font_h, name) for name in ['font_char_s', 'font_sentence_s', 'font_ruby_info_s'])
    table = main_font[main_font.index('typedef struct control_code_s'):main_font.index('extern int mFont_CodeSize_get')]
    basic = ['mFont_Check_Cont', 'mFont_Get_TagSize', 'mFont_Get_TagGroup', 'mFont_Get_TagId', 'mFont_Check_Tag',
             'mFont_Check_TagId', 'mFont_Get_TagPrmU8', 'mFont_Get_TagPrmU16', 'mFontTag_get_KanjiCom', 'mFontTag_Get_Ruby']
    # Definitions retain their production dependency order where required.
    functions = [function(font, name) for name in basic]
    functions += [function(main_font, name) for name in [
        'mFont_CodeSize_get', 'mFont_cont_attr_get',
        'mFontChar_ContProc_set_color_char', 'mFontChar_ContProc_set_char_scale', 'mFontChar_cont_proc_get',
        'mFontChar_TagProc_Base_KanjiCom', 'mFontChar_TagProc_Sys_Scale', 'mFontChar_TagProc_Sys_Color', 'mFontChar_tag_proc_get',
        'mFontChar_set', 'mFontSentence_line_offset_calc',
        'mFontSentence_ContProc_set_line_offset', 'mFontSentence_ContProc_set_line_type', 'mFontSentence_ContProc_set_line_scale',
        'mFontSentence_ContProc_space', 'mFontSentence_ContProc_font_kigou', 'mFontSentence_cont_proc_get',
        'mFontSentence_TagProc_Sys_Ruby', 'mFontSentence_TagProc_Base_LineOffset',
        'mFontSentence_TagProc_Com_LineTypeTop', 'mFontSentence_TagProc_Com_LineTypeCenter', 'mFontSentence_TagProc_Com_LineTypeBottom',
        'mFontSentence_TagProc_Base_PixSpace', 'mFontSentence_tag_proc_get',
        'mFontSentence_set', 'mFontSentence_gppDraw_main', 'mFontSentence_gppDraw']]
    functions += [function(msg_draw, name) for name in ['mMsg_Get_StartScale', 'mMsg_Get_StartColorId', 'mMsg_Count_LineSize',
                                                       'mMsg_mFontSentence_set', 'mMsg_draw_font']]
    functions += [function(msg, 'mMsg_Draw_Window')]
    members = rarc_members((args.data_dir / 'forest_msg.arc').read_bytes())
    bmg = Bmg(members['msg.bin'])
    mapping = charmap(ROOT / 'include/charmap.h')
    sizes = control_sizes(ROOT / 'src/game/m_font_main.c_inc')
    with tempfile.TemporaryDirectory(prefix='eplus-dialogue-') as directory:
        work = Path(directory)
        (work / 'psp2/kernel').mkdir(parents=True)
        (work / 'psp2/kernel/clib.h').write_text('char* sceClibStrncpy(char*,const char*,unsigned);\n')
        c_file = work / 'test.c'
        c_file.write_text('\n'.join([PRELUDE, '#include "charmap.h"', enums, constants, types, table, MOCKS, *functions, TESTS]))
        fixture = bytearray(struct.pack('<I', bmg.count))
        for index in range(bmg.count):
            raw = bmg.message(index)
            output = bytearray()
            line = 0
            for item in tokens(raw, sizes):
                if item['kind'] != 'glyph':
                    continue
                char = mapping[item['bank']].get(item['code'], '')
                if char == '�':
                    continue
                encoded = char.encode()
                if len(output) + len(encoded) > 511:
                    break
                if char == '\n':
                    line += 1
                    if line == 4:
                        break
                output += encoded
            output = output.rstrip(b' \n')
            fixture += struct.pack('<I', len(raw)) + raw + struct.pack('<I', len(output)) + output
        (work / 'records.bin').write_bytes(fixture)
        command = ['cc', '-std=gnu11', '-O1', '-g', '-fsanitize=address,undefined', '-fno-omit-frame-pointer',
                   '-DTARGET_PC', '-DTARGET_VITA', '-I'+str(work), '-I'+str(ROOT / 'pc/include'), '-I'+str(ROOT / 'include'),
                   '-I'+str(args.rubi_source / 'core'), str(c_file), str(ROOT / 'pc/src/pc_ac_dialogue.c'),
                   str(args.rubi_source / 'core/hook_place.c'), str(args.rubi_source / 'core/hook_text.c'), '-lm', '-o', str(work / 'test')]
        subprocess.run(command, check=True)
        subprocess.run([str(work / 'test'), str(work / 'records.bin')], check=True)


if __name__ == '__main__':
    main()
