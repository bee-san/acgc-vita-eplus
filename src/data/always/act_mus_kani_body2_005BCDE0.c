#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 int_ike_kani_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 int_ike_kani_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_kani_body2_005BCDE0/int_ike_kani_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 act_mus_kani_body2[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 act_mus_kani_body2[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_kani_body2_005BCDE0/act_mus_kani_body2.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 act_mus_kani_body1[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 act_mus_kani_body1[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_kani_body2_005BCDE0/act_mus_kani_body1.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx act_m_kani_v[0x2A0 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx act_m_kani_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/act_mus_kani_body2_005BCDE0/act_m_kani_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx act_m_mu_kani1T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_kani_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, act_mus_kani_body1),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(act_m_kani_v, 21, 0),
gsSPNTrianglesInit_5b(16, 0, 1, 2, 0, 2, 3, 0, 4, 5),
gsSPNTriangles_5b(0, 5, 1, 6, 0, 7, 6, 4, 0, 8, 5, 4),
gsSPNTriangles_5b(8, 4, 6, 9, 1, 8, 10, 2, 1, 10, 1, 9),
gsSPNTriangles_5b(11, 3, 2, 11, 2, 10, 7, 0, 3, 7, 3, 11),
gsSPNTriangles_5b(1, 5, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, act_mus_kani_body2),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPNTrianglesInit_5b(8, 12, 13, 14, 13, 15, 14, 16, 13, 17),
gsSPNTriangles_5b(13, 12, 17, 13, 18, 19, 13, 19, 15, 16, 20, 18),
gsSPNTriangles_5b(16, 18, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx act_m_mu_kani2T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_kani_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, act_mus_kani_body1),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(&act_m_kani_v[21], 21, 0),
gsSPNTrianglesInit_5b(16, 0, 1, 2, 0, 2, 3, 3, 2, 4),
gsSPNTriangles_5b(3, 4, 5, 5, 4, 6, 5, 6, 7, 7, 6, 8),
gsSPNTriangles_5b(6, 9, 8, 8, 9, 10, 8, 10, 11, 11, 1, 0),
gsSPNTriangles_5b(11, 10, 1, 1, 6, 4, 1, 4, 2, 1, 10, 9),
gsSPNTriangles_5b(1, 9, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, act_mus_kani_body2),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPNTrianglesInit_5b(8, 12, 13, 14, 12, 14, 15, 15, 14, 16),
gsSPNTriangles_5b(15, 16, 17, 15, 18, 19, 12, 15, 19, 15, 17, 20),
gsSPNTriangles_5b(18, 15, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_act_mus_kani_body2_005BCDE0_c(void) {
    pc_load_asset("assets/forestd/act_mus_kani_body2_005BCDE0/int_ike_kani_pal.bin", int_ike_kani_pal, 0x20, 0x5BCF60, 2, 1);
    pc_load_asset("assets/forestd/act_mus_kani_body2_005BCDE0/act_mus_kani_body2.bin", act_mus_kani_body2, 0x200, 0x5BCF80, 2, 0);
    pc_load_asset("assets/forestd/act_mus_kani_body2_005BCDE0/act_mus_kani_body1.bin", act_mus_kani_body1, 0x200, 0x5BD180, 2, 0);
    pc_load_asset("assets/forestd/act_mus_kani_body2_005BCDE0/act_m_kani_v.bin", act_m_kani_v, 0x2A0, 0x5BD380, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
