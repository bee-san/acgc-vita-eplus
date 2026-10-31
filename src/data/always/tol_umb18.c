#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 tol_umb18_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 tol_umb18_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tol_umb18/tol_umb18_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 tol_umb18_kasa1_tex_txt[0x100] ATTRIBUTE_ALIGN(32);
#else
static u8 tol_umb18_kasa1_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tol_umb18/tol_umb18_kasa1_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 tol_umb18_kasa2_tex_txt[0x40] ATTRIBUTE_ALIGN(32);
#else
static u8 tol_umb18_kasa2_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tol_umb18/tol_umb18_kasa2_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 tol_umb18_tuka_tex_txt[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 tol_umb18_tuka_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tol_umb18/tol_umb18_tuka_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx tol_umb_18_v[0x390 / sizeof(Vtx)];
#else
Vtx tol_umb_18_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/tol_umb18/tol_umb_18_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx kasa_umb18_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED),
gsDPLoadTLUT_Dolphin(15, 16, 1, tol_umb18_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 32, tol_umb18_kasa1_tex_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_REPEAT, GX_CLAMP, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(tol_umb_18_v, 30, 0),
gsSPNTrianglesInit_5b(18, 0, 1, 2, 3, 1, 0, 0, 4, 3),
gsSPNTriangles_5b(5, 6, 7, 5, 8, 9, 9, 6, 5, 10, 11, 12),
gsSPNTriangles_5b(11, 13, 14, 14, 12, 11, 15, 16, 17, 18, 15, 19),
gsSPNTriangles_5b(20, 21, 22, 23, 24, 25, 24, 26, 27, 21, 28, 29),
gsSPNTriangles_5b(17, 19, 15, 29, 22, 21, 27, 25, 24, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx e_umb18_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED),
gsDPLoadTLUT_Dolphin(15, 16, 1, tol_umb18_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 8, 16, tol_umb18_kasa2_tex_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_REPEAT, GX_CLAMP, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(&tol_umb_18_v[30], 27, 0),
gsSPNTrianglesInit_5b(4, 0, 1, 2, 0, 3, 1, 4, 5, 6),
gsSPNTriangles_5b(4, 7, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, tol_umb18_tuka_tex_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPNTrianglesInit_5b(15, 8, 9, 10, 9, 11, 10, 12, 13, 14),
gsSPNTriangles_5b(13, 15, 14, 16, 17, 18, 19, 18, 20, 17, 16, 21),
gsSPNTriangles_5b(22, 21, 11, 13, 23, 24, 13, 24, 25, 13, 25, 15),
gsSPNTriangles_5b(20, 26, 19, 18, 19, 16, 21, 22, 17, 11, 9, 22),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_tol_umb18_c(void) {
    pc_load_asset("assets/forestd/tol_umb18/tol_umb18_pal.bin", tol_umb18_pal, 0x20, 0x4F6FA0, 2, 1);
    pc_load_asset("assets/forestd/tol_umb18/tol_umb18_kasa1_tex_txt.bin", tol_umb18_kasa1_tex_txt, 0x100, 0x4F6FC0, 2, 0);
    pc_load_asset("assets/forestd/tol_umb18/tol_umb18_kasa2_tex_txt.bin", tol_umb18_kasa2_tex_txt, 0x40, 0x4F70C0, 2, 0);
    pc_load_asset("assets/forestd/tol_umb18/tol_umb18_tuka_tex_txt.bin", tol_umb18_tuka_tex_txt, 0x200, 0x4F7100, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
