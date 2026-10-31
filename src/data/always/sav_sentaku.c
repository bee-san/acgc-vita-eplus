#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 ctl_win_tagu3_tex[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 ctl_win_tagu3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sav_sentaku/ctl_win_tagu3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx sav_sentaku_v[0x40 / sizeof(Vtx)];
#else
Vtx sav_sentaku_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/sav_sentaku/sav_sentaku_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx sav_sentaku_taguT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_PASS, G_RM_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 32, 16, ctl_win_tagu3_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(sav_sentaku_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_sav_sentaku_c(void) {
    pc_load_asset("assets/forestd/sav_sentaku/ctl_win_tagu3_tex.bin", ctl_win_tagu3_tex, 0x200, 0x3BED40, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
