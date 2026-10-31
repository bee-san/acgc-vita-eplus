#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_sightmap_shadow_tex[0x200];
#else
u8 obj_sightmap_shadow_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_sightmap_shadow/obj_sightmap_shadow_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_sightmap_shadow_v[0x40 / sizeof(Vtx)];
#else
Vtx obj_sightmap_shadow_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_sightmap_shadow/obj_sightmap_shadow_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_sightmap_shadowT_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 32, 32, obj_sightmap_shadow_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_CLAMP, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_sightmap_shadowT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};
