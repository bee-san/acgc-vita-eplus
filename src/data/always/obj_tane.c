#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 obj_item_tane_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 obj_item_tane_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_tane/obj_item_tane_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 obj_item_tane_tex[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 obj_item_tane_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_tane/obj_item_tane_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx obj_item_tane_v[0x40 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx obj_item_tane_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_tane/obj_item_tane_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_taneT_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPLoadTLUT_Dolphin(15, 16, 1, obj_item_tane_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 16, obj_item_tane_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_taneT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_item_tane_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_tane_c(void) {
    pc_load_asset("assets/forestd/obj_tane/obj_item_tane_pal.bin", obj_item_tane_pal, 0x20, 0x7D6C0, 2, 1);
    pc_load_asset("assets/forestd/obj_tane/obj_item_tane_tex.bin", obj_item_tane_tex, 0x80, 0x7D6E0, 2, 0);
    pc_load_asset("assets/forestd/obj_tane/obj_item_tane_v.bin", obj_item_tane_v, 0x40, 0x7D760, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
