#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 int_ike_yado_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 int_ike_yado_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_yado_body_005C75E0/int_ike_yado_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 act_mus_yado_body[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 act_mus_yado_body[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_yado_body_005C75E0/act_mus_yado_body.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 act_mus_yado_body2[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 act_mus_yado_body2[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_yado_body_005C75E0/act_mus_yado_body2.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 act_mus_yado_body3[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 act_mus_yado_body3[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_yado_body_005C75E0/act_mus_yado_body3.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx act_m_yado_v[0x260 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx act_m_yado_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/act_mus_yado_body_005C75E0/act_m_yado_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx act_m_mu_yado1T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_yado_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 16, act_mus_yado_body3),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(act_m_yado_v, 22, 0),
gsSPNTrianglesInit_5b(12, 0, 1, 2, 3, 0, 2, 4, 1, 0),
gsSPNTriangles_5b(3, 5, 0, 5, 6, 4, 5, 4, 0, 7, 1, 4),
gsSPNTriangles_5b(6, 7, 4, 7, 8, 1, 8, 9, 1, 9, 10, 1),
gsSPNTriangles_5b(10, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 16, act_mus_yado_body2),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPNTrianglesInit_5b(12, 11, 12, 13, 11, 13, 14, 11, 15, 16),
gsSPNTriangles_5b(11, 14, 15, 17, 16, 18, 17, 11, 16, 19, 20, 21),
gsSPNTriangles_5b(19, 17, 18, 19, 18, 20, 19, 11, 17, 12, 19, 21),
gsSPNTriangles_5b(12, 11, 19, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx act_m_mu_yado2_1T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_yado_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 64, act_mus_yado_body),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(&act_m_yado_v[22], 8, 0),
gsSPNTrianglesInit_5b(9, 0, 1, 2, 1, 3, 4, 1, 4, 2),
gsSPNTriangles_5b(3, 5, 4, 1, 6, 3, 3, 6, 5, 6, 7, 5),
gsSPNTriangles_5b(0, 6, 1, 0, 7, 6, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx act_m_mu_yado2_2T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_yado_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 64, act_mus_yado_body),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(&act_m_yado_v[30], 8, 0),
gsSPNTrianglesInit_5b(9, 0, 1, 2, 1, 3, 4, 1, 4, 2),
gsSPNTriangles_5b(3, 5, 4, 1, 6, 3, 3, 6, 5, 6, 7, 5),
gsSPNTriangles_5b(0, 6, 1, 0, 7, 6, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_act_mus_yado_body_005C75E0_c(void) {
    pc_load_asset("assets/forestd/act_mus_yado_body_005C75E0/int_ike_yado_pal.bin", int_ike_yado_pal, 0x20, 0x5C7760, 2, 1);
    pc_load_asset("assets/forestd/act_mus_yado_body_005C75E0/act_mus_yado_body.bin", act_mus_yado_body, 0x200, 0x5C7780, 2, 0);
    pc_load_asset("assets/forestd/act_mus_yado_body_005C75E0/act_mus_yado_body2.bin", act_mus_yado_body2, 0x80, 0x5C7980, 2, 0);
    pc_load_asset("assets/forestd/act_mus_yado_body_005C75E0/act_mus_yado_body3.bin", act_mus_yado_body3, 0x80, 0x5C7A00, 2, 0);
    pc_load_asset("assets/forestd/act_mus_yado_body_005C75E0/act_m_yado_v.bin", act_m_yado_v, 0x260, 0x5C7A80, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
