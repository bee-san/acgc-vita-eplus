#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 obj_pstump_shadow_tex[0x200] ATTRIBUTE_ALIGN(32);
#else
static u8 obj_pstump_shadow_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_pstump5_shadow/obj_pstump_shadow_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_pstump5_shadow_v[0x40 / sizeof(Vtx)];
#else
Vtx obj_pstump5_shadow_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_pstump5_shadow/obj_pstump5_shadow_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_pstump5_shadowT_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 32, 32, obj_pstump_shadow_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_pstump5_shadowT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_pstump5_shadow_c(void) {
    pc_load_asset("assets/forestd/obj_pstump5_shadow/obj_pstump_shadow_tex.bin", obj_pstump_shadow_tex, 0x200, 0x74200, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
