#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 int_ike_nomi_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 int_ike_nomi_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_nomi_body_005C26E0/int_ike_nomi_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 act_mus_nomi_body[0x100] ATTRIBUTE_ALIGN(32);
#else
static u8 act_mus_nomi_body[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_mus_nomi_body_005C26E0/act_mus_nomi_body.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx act_m_nomi_v[0x80 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx act_m_nomi_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/act_mus_nomi_body_005C26E0/act_m_nomi_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx act_m_mu_nomi1T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_nomi_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 32, act_mus_nomi_body),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(act_m_nomi_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx act_m_mu_nomi2T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_nomi_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 32, act_mus_nomi_body),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(&act_m_nomi_v[4], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_act_mus_nomi_body_005C26E0_c(void) {
    pc_load_asset("assets/forestd/act_mus_nomi_body_005C26E0/int_ike_nomi_pal.bin", int_ike_nomi_pal, 0x20, 0x5C2860, 2, 1);
    pc_load_asset("assets/forestd/act_mus_nomi_body_005C26E0/act_mus_nomi_body.bin", act_mus_nomi_body, 0x100, 0x5C2880, 2, 0);
    pc_load_asset("assets/forestd/act_mus_nomi_body_005C26E0/act_m_nomi_v.bin", act_m_nomi_v, 0x80, 0x5C2980, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
