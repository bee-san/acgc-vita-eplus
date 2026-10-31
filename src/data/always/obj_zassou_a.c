#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_zassou_tex[0x400];
#else
u8 obj_zassou_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_zassou_a/obj_zassou_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_zassou_a_v[0x40 / sizeof(Vtx)];
#else
Vtx obj_zassou_a_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_zassou_a/obj_zassou_a_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_zassou_aT_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 64, 32, obj_zassou_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 3, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_zassou_aT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_zassou_a_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};
