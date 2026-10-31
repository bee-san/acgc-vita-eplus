#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 int_ike_molcenter_wall[0x20] ATTRIBUTE_ALIGN(32);
#else
static u8 int_ike_molcenter_wall[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_item_movechair/int_ike_molcenter_wall.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 int_ike_molcenter_locker[0x20] ATTRIBUTE_ALIGN(32);
#else
static u8 int_ike_molcenter_locker[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_item_movechair/int_ike_molcenter_locker.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 int_ike_molcenter_chair3[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 int_ike_molcenter_chair3[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_item_movechair/int_ike_molcenter_chair3.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 int_ike_molcenter_chair1[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 int_ike_molcenter_chair1[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_item_movechair/int_ike_molcenter_chair1.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 int_ike_molcenter_chair2[0x40] ATTRIBUTE_ALIGN(32);
#else
static u8 int_ike_molcenter_chair2[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_item_movechair/int_ike_molcenter_chair2.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_item_movechair_v[0x2E0 / sizeof(Vtx)];
#else
Vtx obj_item_movechair_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_item_movechair/obj_item_movechair_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_item_movechair_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_molcenter_locker),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 8, int_ike_molcenter_chair2),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(obj_item_movechair_v, 14, 0),
gsSPNTrianglesInit_5b(8, 0, 1, 2, 0, 2, 3, 0, 4, 1),
gsSPNTriangles_5b(5, 6, 7, 5, 7, 8, 9, 10, 11, 9, 11, 12),
gsSPNTriangles_5b(11, 13, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 16, int_ike_molcenter_chair1),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&obj_item_movechair_v[14], 20, 0),
gsSPNTrianglesInit_5b(10, 0, 1, 2, 0, 2, 3, 4, 5, 6),
gsSPNTriangles_5b(4, 6, 7, 8, 9, 10, 8, 10, 11, 12, 13, 14),
gsSPNTriangles_5b(12, 14, 15, 16, 17, 18, 16, 18, 19, 0, 0, 0),
gsDPLoadTLUT_Dolphin(15, 16, 1, int_ike_molcenter_wall),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 16, 16, int_ike_molcenter_chair3),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&obj_item_movechair_v[34], 12, 0),
gsSPNTrianglesInit_5b(6, 0, 1, 2, 0, 2, 3, 4, 5, 6),
gsSPNTriangles_5b(4, 6, 7, 8, 9, 10, 8, 10, 11, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_item_movechair_c(void) {
    pc_load_asset("assets/forestd/obj_item_movechair/int_ike_molcenter_wall.bin", int_ike_molcenter_wall, 0x20, 0x63FC20, 2, 0);
    pc_load_asset("assets/forestd/obj_item_movechair/int_ike_molcenter_locker.bin", int_ike_molcenter_locker, 0x20, 0x63FC40, 2, 0);
    pc_load_asset("assets/forestd/obj_item_movechair/int_ike_molcenter_chair3.bin", int_ike_molcenter_chair3, 0x80, 0x63FC60, 2, 0);
    pc_load_asset("assets/forestd/obj_item_movechair/int_ike_molcenter_chair1.bin", int_ike_molcenter_chair1, 0x80, 0x63FCE0, 2, 0);
    pc_load_asset("assets/forestd/obj_item_movechair/int_ike_molcenter_chair2.bin", int_ike_molcenter_chair2, 0x40, 0x63FD60, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
