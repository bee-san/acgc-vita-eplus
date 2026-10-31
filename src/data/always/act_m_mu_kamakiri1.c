#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx act_m_kamakiri_v[0x120 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx act_m_kamakiri_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/act_m_mu_kamakiri1/act_m_kamakiri_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 act_m_kamakiri_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 act_m_kamakiri_pal[] = {
#include "assets/forestd/act_m_mu_kamakiri1/act_m_kamakiri_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 act_m_kamakiri[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 act_m_kamakiri[] = {
#include "assets/forestd/act_m_mu_kamakiri1/act_m_kamakiri.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx act_m_mu_kamakiri1T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(65535, 65535, 0, G_TX_RENDERTILE, G_ON),
gsDPPipeSync(),
gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 255, 255, 255, 255),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPPipeSync(),
gsDPSetTextureLUT(G_TT_RGBA16),
gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, act_m_kamakiri_pal),
gsDPTileSync(),
gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 496, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD),
gsDPLoadSync(),
gsDPLoadTLUTCmd(G_TX_LOADTILE, 15),
gsDPPipeSync(),
gsDPSetTextureImage(G_IM_FMT_CI, G_IM_SIZ_16b, 1, act_m_kamakiri),
gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_MIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD),
gsDPLoadSync(),
gsDPLoadBlock(G_TX_LOADTILE, 0, 0, 255, 2048),
gsDPPipeSync(),
gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_4b, 1, 0, G_TX_RENDERTILE, 15, G_TX_MIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD),
gsDPSetTileSize(G_TX_RENDERTILE, 0, 0, 60, 252),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(act_m_kamakiri_v, 14, 0),
gsSP2Triangles(0, 1, 2, 0, 3, 4, 1, 0),
gsSP2Triangles(3, 5, 4, 0, 1, 6, 7, 0),
gsSP2Triangles(1, 8, 6, 0, 9, 4, 5, 0),
gsSP2Triangles(9, 1, 4, 0, 10, 11, 1, 0),
gsSP2Triangles(12, 13, 1, 0, 13, 8, 1, 0),
gsSP2Triangles(0, 2, 1, 0, 3, 1, 4, 0),
gsSP2Triangles(3, 4, 5, 0, 1, 7, 6, 0),
gsSP2Triangles(1, 6, 8, 0, 9, 5, 4, 0),
gsSP2Triangles(9, 4, 1, 0, 10, 1, 11, 0),
gsSP2Triangles(12, 1, 13, 0, 13, 1, 8, 0),
gsSPEndDisplayList(),
};

Gfx act_m_mu_kamakiri2_2T_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(65535, 65535, 0, G_TX_RENDERTILE, G_ON),
gsDPPipeSync(),
gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 255, 255, 255, 255, 160),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPPipeSync(),
gsDPSetTextureLUT(G_TT_RGBA16),
gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, act_m_kamakiri_pal),
gsDPTileSync(),
gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 496, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD),
gsDPLoadSync(),
gsDPLoadTLUTCmd(G_TX_LOADTILE, 15),
gsDPPipeSync(),
gsDPSetTextureImage(G_IM_FMT_CI, G_IM_SIZ_16b, 1, act_m_kamakiri),
gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_MIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD),
gsDPLoadSync(),
gsDPLoadBlock(G_TX_LOADTILE, 0, 0, 255, 2048),
gsDPPipeSync(),
gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_4b, 1, 0, G_TX_RENDERTILE, 15, G_TX_MIRROR | G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD),
gsDPSetTileSize(G_TX_RENDERTILE, 0, 0, 60, 252),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(&act_m_kamakiri_v[14], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
gsSP2Triangles(0, 2, 1, 0, 0, 3, 2, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_act_m_mu_kamakiri1_c(void) {
    pc_load_asset("assets/forestd/act_m_mu_kamakiri1/act_m_kamakiri_v.bin", act_m_kamakiri_v, 0x120, 0x5BC6A0, 2, 2);
    pc_load_asset("assets/forestd/act_m_mu_kamakiri1/act_m_kamakiri_pal.bin", act_m_kamakiri_pal, 0x20, 0x5BC7C0, 2, 1);
    pc_load_asset("assets/forestd/act_m_mu_kamakiri1/act_m_kamakiri.bin", act_m_kamakiri, 0x200, 0x5BC7E0, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
