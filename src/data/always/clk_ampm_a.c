#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 clk_ampm_am_tex_rgb_ia8[0x800];
#else
u8 clk_ampm_am_tex_rgb_ia8[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/clk_ampm_a/clk_ampm_am_tex_rgb_ia8.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 clk_ampm_pm_tex_rgb_ia8[0x800];
#else
u8 clk_ampm_pm_tex_rgb_ia8[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/clk_ampm_a/clk_ampm_pm_tex_rgb_ia8.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx clk_ampm_a_v[0x40 / sizeof(Vtx)];
#else
Vtx clk_ampm_a_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/clk_ampm_a/clk_ampm_a_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx clk_ampm_aT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 32, 64, anime_1_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_REPEAT, GX_MIRROR, 0, 0),
gsSPDisplayList(anime_2_txt),
gsSPVertex(clk_ampm_a_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};
