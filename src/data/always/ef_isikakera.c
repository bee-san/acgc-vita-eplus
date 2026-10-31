#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 ef_isikakera_pal[0x20 / sizeof(u16)];
#else
u16 ef_isikakera_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_isikakera/ef_isikakera_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 ef_isikakera1[0x80];
#else
u8 ef_isikakera1[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_isikakera/ef_isikakera1.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx ef_isikakera_v[0xE0 / sizeof(Vtx)];
#else
Vtx ef_isikakera_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/ef_isikakera/ef_isikakera_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx ef_isikakera_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2),
gsDPLoadTLUT_Dolphin(15, 16, 1, ef_isikakera_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 16, ef_isikakera1),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(ef_isikakera_v, 14, 0),
gsSPNTrianglesInit_5b(8, 0, 1, 2, 0, 2, 3, 4, 5, 6),
gsSPNTriangles_5b(4, 6, 2, 7, 8, 9, 7, 9, 10, 11, 12, 13),
gsSPNTriangles_5b(6, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};
