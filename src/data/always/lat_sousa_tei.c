#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 lat_sousa_tei_tex[0x400] ATTRIBUTE_ALIGN(32);
#else
static u8 lat_sousa_tei_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/lat_sousa_tei_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 lat_sousa_2b1_tex[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 lat_sousa_2b1_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/lat_sousa_2b1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 cal_hyouji_yaji2_tex[0x400];
#else
u8 cal_hyouji_yaji2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/cal_hyouji_yaji2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 std_tex[0x800] ATTRIBUTE_ALIGN(32);
#else
static u8 std_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/std_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 cal_hyouji_st1_tex_rgb_ia8[0x1000];
#else
u8 cal_hyouji_st1_tex_rgb_ia8[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/cal_hyouji_st1_tex_rgb_ia8.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 cal_hyouji_st5_tex_rgb_ia8[0x1000];
#else
u8 cal_hyouji_st5_tex_rgb_ia8[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/cal_hyouji_st5_tex_rgb_ia8.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 lat_tegami_b3_tex[0x800] ATTRIBUTE_ALIGN(32);
#else
static u8 lat_tegami_b3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/lat_tegami_b3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 cal_hyouji_2b1_tex_rgb_i4[0x200];
#else
u8 cal_hyouji_2b1_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lat_sousa_tei/cal_hyouji_2b1_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx cal_hyouji_v[0x1C0 / sizeof(Vtx)];
#else
Vtx cal_hyouji_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/lat_sousa_tei/cal_hyouji_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx cal_hyouji_b2_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL1, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_PASS, G_RM_AA_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, lat_tegami_b3_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 32, 32, cal_hyouji_2b1_tex_rgb_i4),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 1, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPVertex(cal_hyouji_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx cal_hyouji_3DT_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 255, 255, 255, 255),
gsDPSetEnvColor(0, 0, 0, 255),
gsDPSetRenderMode(G_RM_PASS, G_RM_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 32, 64, std_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&cal_hyouji_v[4], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx cal_hyouji_shitaT_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 0, 0, 0, 255),
gsDPSetRenderMode(G_RM_PASS, G_RM_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 32, 32, lat_sousa_2b1_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&cal_hyouji_v[8], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx cal_hyouji_amojiT_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 255, 255, 255, 255),
gsDPSetEnvColor(30, 130, 55, 255),
gsDPSetRenderMode(G_RM_PASS, G_RM_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 64, 16, lat_sousa_tei_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&cal_hyouji_v[12], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 3, 0, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx cal_hyouji_stT_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 215, 215, 215, 255),
gsDPSetEnvColor(50, 50, 50, 255),
gsDPSetRenderMode(G_RM_PASS, G_RM_XLU_SURF2),
gsSPVertex(&cal_hyouji_v[16], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx cal_hyoji_yaji1T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 255, 165, 255, 255),
gsDPSetEnvColor(70, 0, 0, 255),
gsDPSetRenderMode(G_RM_PASS, G_RM_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, cal_hyouji_yaji2_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&cal_hyouji_v[20], 8, 0),
gsSPEndDisplayList(),
};

Gfx cal_hyoji_yajiA_gfx[] ATTRIBUTE_ALIGN(8) = {
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx cal_hyoji_yajiB_gfx[] ATTRIBUTE_ALIGN(8) = {
gsSPNTrianglesInit_5b(2, 4, 5, 6, 5, 7, 6, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_lat_sousa_tei_c(void) {
    pc_load_asset("assets/forestd/lat_sousa_tei/lat_sousa_tei_tex.bin", lat_sousa_tei_tex, 0x400, 0x3A25A0, 2, 0);
    pc_load_asset("assets/forestd/lat_sousa_tei/lat_sousa_2b1_tex.bin", lat_sousa_2b1_tex, 0x200, 0x3A29A0, 2, 0);
    pc_load_asset("assets/forestd/lat_sousa_tei/std_tex.bin", std_tex, 0x800, 0x3A2FA0, 2, 0);
    pc_load_asset("assets/forestd/lat_sousa_tei/lat_tegami_b3_tex.bin", lat_tegami_b3_tex, 0x800, 0x3A57A0, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
