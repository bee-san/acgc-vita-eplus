#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 obj_item_matutake_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 obj_item_matutake_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/item_matutake_modelT/obj_item_matutake_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 obj_item_matutake_tex[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 obj_item_matutake_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/item_matutake_modelT/obj_item_matutake_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx obj_item_matutake_v[0x40 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx obj_item_matutake_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/item_matutake_modelT/obj_item_matutake_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx item_matutake_modelT[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED),
gsDPLoadTLUT_Dolphin(15, 16, 1, obj_item_matutake_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, obj_item_matutake_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_CLAMP, GX_CLAMP, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(obj_item_matutake_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_item_matutake_modelT_c(void) {
    pc_load_asset("assets/forestd/item_matutake_modelT/obj_item_matutake_pal.bin", obj_item_matutake_pal, 0x20, 0x3659A0, 2, 1);
    pc_load_asset("assets/forestd/item_matutake_modelT/obj_item_matutake_tex.bin", obj_item_matutake_tex, 0x200, 0x3659C0, 2, 0);
    pc_load_asset("assets/forestd/item_matutake_modelT/obj_item_matutake_v.bin", obj_item_matutake_v, 0x40, 0x365BC0, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
