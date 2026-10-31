#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 logo_ep_1_h_tex[0xF00] ATTRIBUTE_ALIGN(32);
#else
static u8 logo_ep_1_h_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_1_h_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 logo_ep_2_h_tex[0x1000] ATTRIBUTE_ALIGN(32);
#else
static u8 logo_ep_2_h_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_2_h_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 logo_ep_3_h_tex[0x1000] ATTRIBUTE_ALIGN(32);
#else
static u8 logo_ep_3_h_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_3_h_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 logo_ep_4_h_tex[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 logo_ep_4_h_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_4_h_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 logo_back_tex[0x400] ATTRIBUTE_ALIGN(32);
#else
static u8 logo_back_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/logo_ep_2_h_0050B7C0/logo_back_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx logo_ep_v[0x430 / sizeof(Vtx)];
#else
Vtx logo_ep_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx logo_point_ep_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, logo_ep_4_h_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPVertex(logo_ep_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx logo_back_epT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_8b, 32, 32, logo_back_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPVertex(&logo_ep_v[4], 32, 0),
gsSPNTrianglesInit_5b(30, 0, 1, 2, 1, 3, 2, 3, 4, 2),
gsSPNTriangles_5b(0, 5, 1, 0, 6, 5, 6, 7, 5, 6, 8, 7),
gsSPNTriangles_5b(8, 9, 7, 8, 10, 9, 10, 11, 9, 10, 12, 11),
gsSPNTriangles_5b(12, 13, 11, 12, 14, 13, 14, 15, 13, 14, 16, 15),
gsSPNTriangles_5b(16, 17, 15, 16, 18, 17, 4, 19, 2, 19, 20, 2),
gsSPNTriangles_5b(19, 21, 20, 19, 22, 21, 22, 23, 21, 22, 24, 23),
gsSPNTriangles_5b(24, 25, 23, 24, 26, 25, 26, 27, 25, 4, 28, 19),
gsSPNTriangles_5b(4, 29, 28, 29, 30, 28, 29, 31, 30, 0, 0, 0),
gsSPVertex(&logo_ep_v[36], 17, 0),
gsSPNTrianglesInit_5b(15, 0, 1, 2, 0, 3, 1, 3, 4, 1),
gsSPNTriangles_5b(3, 5, 4, 5, 6, 4, 5, 7, 6, 7, 8, 6),
gsSPNTriangles_5b(7, 9, 8, 9, 10, 8, 9, 11, 10, 11, 12, 10),
gsSPNTriangles_5b(11, 13, 12, 13, 14, 12, 13, 15, 14, 15, 16, 14),
gsSPEndDisplayList(),
};

Gfx logo_type2_epT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, logo_ep_3_h_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPVertex(&logo_ep_v[53], 14, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, logo_ep_2_h_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPNTrianglesInit_5b(2, 4, 5, 6, 4, 6, 7, 0, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 120, 32, logo_ep_1_h_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPNTrianglesInit_5b(4, 8, 9, 10, 8, 10, 11, 12, 13, 8),
gsSPNTriangles_5b(12, 8, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_logo_ep_2_h_0050B7C0_c(void) {
    pc_load_asset("assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_1_h_tex.bin", logo_ep_1_h_tex, 0xF00, 0x50B940, 2, 0);
    pc_load_asset("assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_2_h_tex.bin", logo_ep_2_h_tex, 0x1000, 0x50C840, 2, 0);
    pc_load_asset("assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_3_h_tex.bin", logo_ep_3_h_tex, 0x1000, 0x50D840, 2, 0);
    pc_load_asset("assets/forestd/logo_ep_2_h_0050B7C0/logo_ep_4_h_tex.bin", logo_ep_4_h_tex, 0x80, 0x50E840, 2, 0);
    pc_load_asset("assets/forestd/logo_ep_2_h_0050B7C0/logo_back_tex.bin", logo_back_tex, 0x400, 0x50E8C0, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
