#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 obj_w_palm_leaf_tex[0x800] ATTRIBUTE_ALIGN(32);
#else
static u8 obj_w_palm_leaf_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_w_palm3_trunk/obj_w_palm_leaf_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 obj_w_palm_young_tex[0x800] ATTRIBUTE_ALIGN(32);
#else
static u8 obj_w_palm_young_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_w_palm3_trunk/obj_w_palm_young_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_w_palm3_v[0x170 / sizeof(Vtx)];
#else
Vtx obj_w_palm3_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_w_palm3_trunk/obj_w_palm3_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_w_palm3_leafT_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 128, 32, obj_w_palm_leaf_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 7, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_w_palm3_leafT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_w_palm3_v, 16, 0),
gsSPNTrianglesInit_5b(8, 0, 1, 2, 0, 2, 3, 4, 5, 6),
gsSPNTriangles_5b(4, 6, 7, 8, 9, 10, 8, 10, 11, 12, 13, 14),
gsSPNTriangles_5b(12, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_w_palm3_trunkT_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 64, 64, obj_w_palm_young_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 7, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_w_palm3_trunkT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(&obj_w_palm3_v[16], 7, 0),
gsSPNTrianglesInit_5b(6, 0, 1, 2, 0, 2, 3, 1, 4, 5),
gsSPNTriangles_5b(1, 5, 2, 0, 6, 1, 6, 4, 1, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_w_palm3_trunk_c(void) {
    pc_load_asset("assets/forestd/obj_w_palm3_trunk/obj_w_palm_leaf_tex.bin", obj_w_palm_leaf_tex, 0x800, 0x858A0, 2, 0);
    pc_load_asset("assets/forestd/obj_w_palm3_trunk/obj_w_palm_young_tex.bin", obj_w_palm_young_tex, 0x800, 0x860A0, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
