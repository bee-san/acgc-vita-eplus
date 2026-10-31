#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 obj_shop_net2_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 obj_shop_net2_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_net2/obj_shop_net2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_shop_net2_tex[0x200];
#else
u8 obj_shop_net2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_net2/obj_shop_net2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_shop_net2_v[0x110 / sizeof(Vtx)];
#else
Vtx obj_shop_net2_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_net2/obj_shop_net2_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_net2T_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED),
gsDPLoadTLUT_Dolphin(15, 16, 1, obj_shop_net2_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, obj_shop_net2_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_CLAMP, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPEndDisplayList(),
};

Gfx obj_net2T_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_shop_net2_v, 17, 0),
gsSPNTrianglesInit_5b(13, 0, 1, 2, 0, 2, 3, 0, 4, 1),
gsSPNTriangles_5b(2, 5, 3, 6, 7, 8, 9, 5, 10, 9, 10, 6),
gsSPNTriangles_5b(9, 6, 8, 11, 12, 13, 11, 13, 14, 12, 15, 16),
gsSPNTriangles_5b(12, 16, 13, 12, 11, 15, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_net2_c(void) {
    pc_load_asset("assets/forestd/obj_net2/obj_shop_net2_pal.bin", obj_shop_net2_pal, 0x20, 0x36A300, 2, 1);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
