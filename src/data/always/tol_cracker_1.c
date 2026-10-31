#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 tol_cracker_1_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 tol_cracker_1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tol_cracker_1/tol_cracker_1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 tol_cracker_1_tex[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 tol_cracker_1_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tol_cracker_1/tol_cracker_1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx tol_cracker_1_v[0x1C0 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx tol_cracker_1_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/tol_cracker_1/tol_cracker_1_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx tol_cracker_1T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED),
gsDPLoadTLUT_Dolphin(15, 16, 1, tol_cracker_1_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 64, 16, tol_cracker_1_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(tol_cracker_1_v, 28, 0),
gsSPNTrianglesInit_5b(16, 0, 1, 2, 0, 3, 4, 0, 5, 6),
gsSPNTriangles_5b(7, 8, 0, 9, 10, 0, 11, 12, 0, 0, 13, 14),
gsSPNTriangles_5b(0, 15, 16, 0, 8, 17, 18, 5, 0, 19, 20, 0),
gsSPNTriangles_5b(21, 22, 0, 23, 24, 25, 23, 26, 24, 26, 27, 24),
gsSPNTriangles_5b(27, 25, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_tol_cracker_1_c(void) {
    pc_load_asset("assets/forestd/tol_cracker_1/tol_cracker_1_pal.bin", tol_cracker_1_pal, 0x20, 0x4E5720, 2, 1);
    pc_load_asset("assets/forestd/tol_cracker_1/tol_cracker_1_tex.bin", tol_cracker_1_tex, 0x200, 0x4E5740, 2, 0);
    pc_load_asset("assets/forestd/tol_cracker_1/tol_cracker_1_v.bin", tol_cracker_1_v, 0x1C0, 0x4E5940, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
