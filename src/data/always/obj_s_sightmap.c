#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 obj_sightmap_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 obj_sightmap_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_s_sightmap/obj_sightmap_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_s_sightmap_tex[0x800];
#else
u8 obj_s_sightmap_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_s_sightmap/obj_s_sightmap_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_s_sightmap_v[0x80 / sizeof(Vtx)];
#else
Vtx obj_s_sightmap_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_s_sightmap/obj_s_sightmap_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_s_sightmapT_mat_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPLoadTLUT_Dolphin(15, 16, 1, obj_sightmap_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 64, 64, obj_s_sightmap_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPEndDisplayList(),
};

Gfx obj_s_sightmapT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_s_sightmap_v, 8, 0),
gsSPNTrianglesInit_5b(4, 0, 1, 2, 0, 2, 3, 4, 5, 6),
gsSPNTriangles_5b(4, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_obj_s_sightmap_c(void) {
    pc_load_asset("assets/forestd/obj_s_sightmap/obj_sightmap_pal.bin", obj_sightmap_pal, 0x20, 0x7B000, 2, 1);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
