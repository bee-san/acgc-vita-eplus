#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 obj_s_palm_stump_tex[0x400] ATTRIBUTE_ALIGN(32);
#else
static u8 obj_s_palm_stump_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_s_spstump5/obj_s_palm_stump_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_s_pstump5_v[0x70 / sizeof(Vtx)];
#else
Vtx obj_s_pstump5_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_s_spstump5/obj_s_pstump5_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_s_spstump5T_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 64, 32, obj_s_palm_stump_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 7, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_s_spstump5T_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_s_pstump5_v, 7, 0),
gsSPNTrianglesInit_5b(7, 0, 1, 2, 3, 4, 5, 6, 3, 5),
gsSPNTriangles_5b(5, 4, 1, 4, 2, 1, 6, 1, 0, 6, 5, 1),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_s_spstump5_c(void) {
    pc_load_asset("assets/forestd/obj_s_spstump5/obj_s_palm_stump_tex.bin", obj_s_palm_stump_tex, 0x400, 0x7A0E0, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
