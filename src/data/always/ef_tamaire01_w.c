#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 ef_tamaire01_r_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 ef_tamaire01_r_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_tamaire01_w/ef_tamaire01_r_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 ef_tamaire01_r_tex[0x200];
#else
u8 ef_tamaire01_r_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_tamaire01_w/ef_tamaire01_r_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx ef_tamaire01_r_v[0x40 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx ef_tamaire01_r_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/ef_tamaire01_w/ef_tamaire01_r_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx ef_tamaire01_r_modelT[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPLoadTLUT_Dolphin(15, 16, 1, ef_tamaire01_r_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, ef_tamaire01_r_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(ef_tamaire01_r_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 ef_tamaire01_w_pal[0x20 / sizeof(u16)];
#else
u16 ef_tamaire01_w_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_tamaire01_w/ef_tamaire01_w_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 ef_tamaire01_w_tex[0x200];
#else
u8 ef_tamaire01_w_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_tamaire01_w/ef_tamaire01_w_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx ef_tamaire01_w_v[0x40 / sizeof(Vtx)];
#else
Vtx ef_tamaire01_w_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/ef_tamaire01_w/ef_tamaire01_w_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx ef_tamaire01_w_modelT[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPLoadTLUT_Dolphin(15, 16, 1, ef_tamaire01_w_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, ef_tamaire01_w_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(ef_tamaire01_w_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx ef_tama_shadow_in_v[0x40 / sizeof(Vtx)];
#else
Vtx ef_tama_shadow_in_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/ef_tamaire01_w/ef_tama_shadow_in_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 ef_tama_shadow_in_0[0x100];
#else
u8 ef_tama_shadow_in_0[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_tamaire01_w/ef_tama_shadow_in_0.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx ef_tamaire_shadow_modelT[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, COMBINED, 0, PRIM_LOD_FRAC, 0),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_DECAL2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 32, 16, ef_tama_shadow_in_0),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(ef_tama_shadow_in_v, 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_ef_tamaire01_w_c(void) {
    pc_load_asset("assets/forestd/ef_tamaire01_w/ef_tamaire01_r_pal.bin", ef_tamaire01_r_pal, 0x20, 0x584B80, 2, 1);
    pc_load_asset("assets/forestd/ef_tamaire01_w/ef_tamaire01_r_v.bin", ef_tamaire01_r_v, 0x40, 0x584DA0, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
