#include "types.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lat_tegami_point_tex[0x80];
#else
u8 lat_tegami_point_tex[] = {
#include "assets/forestd/lat_tegami_point/lat_tegami_point_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx lat_point_v[0x40 / sizeof(Vtx)];
#else
Vtx lat_point_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/lat_tegami_point/lat_point_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx lat_point_mT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0),
gsDPSetPrimColor(0, 255, 0, 0, 215, 255),
gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
gsDPSetTextureLUT(G_TT_NONE),
gsDPSetTextureImage(G_IM_FMT_I, G_IM_SIZ_16b, 1, lat_tegami_point_tex),
gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD),
gsDPLoadSync(),
gsDPLoadBlock(G_TX_LOADTILE, 0, 0, 63, 2048),
gsDPPipeSync(),
gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_4b, 1, 0, G_TX_RENDERTILE, 15, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 4, G_TX_NOLOD),
gsDPSetTileSize(G_TX_RENDERTILE, 0, 0, 60, 60),
gsSPVertex(lat_point_v, 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};
