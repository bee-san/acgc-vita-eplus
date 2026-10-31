#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 act_gyoei02_0_int_i4[0x100];
#else
u8 act_gyoei02_0_int_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_gyoei02/act_gyoei02_0_int_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 act_gyoei02_1_int_i4[0x100];
#else
u8 act_gyoei02_1_int_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_gyoei02/act_gyoei02_1_int_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 act_gyoei02_2_int_i4[0x100];
#else
u8 act_gyoei02_2_int_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_gyoei02/act_gyoei02_2_int_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 act_gyoei02_3_int_i4[0x100];
#else
u8 act_gyoei02_3_int_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/act_gyoei02/act_gyoei02_3_int_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx act_gyoei02_00_v[0x40 / sizeof(Vtx)];
#else
Vtx act_gyoei02_00_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/act_gyoei02/act_gyoei02_00_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx act_gyoei02_00_modelT[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, TEXEL1, TEXEL0, PRIM_LOD_FRAC, TEXEL0, 0, 0, 0, COMBINED, COMBINED, 0, PRIMITIVE, 0),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 32, 16, anime_1_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 32, 16, anime_2_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 1, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(act_gyoei02_00_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};
