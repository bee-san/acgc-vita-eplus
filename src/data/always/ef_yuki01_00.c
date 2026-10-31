#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 ef_yuki01_1[0x80];
#else
u8 ef_yuki01_1[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/ef_yuki01_00/ef_yuki01_1.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx ef_yuki01_00_v[0x40 / sizeof(Vtx)];
#else
Vtx ef_yuki01_00_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/ef_yuki01_00/ef_yuki01_00_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx ef_yuki01_setmode[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(PRIMITIVE, 0, SHADE, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetPrimColor(0, 0, 128, 128, 128, 210),
gsDPSetEnvColor(128, 128, 128, 255),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, ef_yuki01_1),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPEndDisplayList(),
};

Gfx ef_yuki01_00_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(ef_yuki01_00_v, 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};
