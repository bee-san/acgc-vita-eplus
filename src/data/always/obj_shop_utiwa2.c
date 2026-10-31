#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 tol_fan2_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 tol_fan2_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_shop_utiwa2/tol_fan2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 tol_fan2_tex_txt[0x400] ATTRIBUTE_ALIGN(32);
#else
static u8 tol_fan2_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_shop_utiwa2/tol_fan2_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_shop_utiwa2_v[0x80 / sizeof(Vtx)];
#else
Vtx obj_shop_utiwa2_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_shop_utiwa2/obj_shop_utiwa2_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_shop_utiwa2_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED),
gsDPLoadTLUT_Dolphin(15, 16, 1, tol_fan2_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 64, 32, tol_fan2_tex_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_CLAMP, GX_CLAMP, 0, 0),
gsDPSetPrimColor(0, 128, 255, 255, 255, 255),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPEndDisplayList(),
};

Gfx obj_shop_utiwa2_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_shop_utiwa2_v, 8, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPNTrianglesInit_5b(2, 4, 5, 6, 4, 6, 7, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_shop_utiwa2_c(void) {
    pc_load_asset("assets/forestd/obj_shop_utiwa2/tol_fan2_pal.bin", tol_fan2_pal, 0x20, 0x36C5E0, 2, 1);
    pc_load_asset("assets/forestd/obj_shop_utiwa2/tol_fan2_tex_txt.bin", tol_fan2_tex_txt, 0x400, 0x36C600, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
