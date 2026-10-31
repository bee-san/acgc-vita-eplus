#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 lat_letter01_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 lat_letter01_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_tegami_fusen_003D6540/lat_letter01_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 lat_letter01_04_tex[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 lat_letter01_04_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_tegami_fusen_003D6540/lat_letter01_04_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 lat_tegami_fusen_tex[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 lat_tegami_fusen_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_tegami_fusen_003D6540/lat_tegami_fusen_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx dia_win3_v[0x130 / sizeof(Vtx)];
#else
Vtx dia_win3_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/lat_tegami_fusen_003D6540/dia_win3_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx dia_win3_wT_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPLoadTLUT_Dolphin(15, 16, 1, lat_letter01_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 16, lat_letter01_04_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_CLAMP, GX_CLAMP, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(dia_win3_v, 15, 0),
gsSPNTrianglesInit_5b(12, 0, 1, 2, 0, 3, 1, 3, 4, 1),
gsSPNTriangles_5b(3, 5, 4, 6, 7, 8, 6, 8, 9, 10, 3, 0),
gsSPNTriangles_5b(10, 11, 3, 6, 12, 7, 12, 13, 7, 3, 11, 5),
gsSPNTriangles_5b(11, 14, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx dia_win3_fusenT_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 100, 100, 135, 255),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, lat_tegami_fusen_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_REPEAT, GX_REPEAT, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(&dia_win3_v[15], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 3, 1, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_lat_tegami_fusen_003D6540_c(void) {
    pc_load_asset("assets/forestd/lat_tegami_fusen_003D6540/lat_letter01_pal.bin", lat_letter01_pal, 0x20, 0x3D66C0, 2, 1);
    pc_load_asset("assets/forestd/lat_tegami_fusen_003D6540/lat_letter01_04_tex.bin", lat_letter01_04_tex, 0x80, 0x3D66E0, 2, 0);
    pc_load_asset("assets/forestd/lat_tegami_fusen_003D6540/lat_tegami_fusen_tex.bin", lat_tegami_fusen_tex, 0x80, 0x3D6760, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
