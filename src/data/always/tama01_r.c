#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 ef_tamaire01_r_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 ef_tamaire01_r_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tama01_r/ef_tamaire01_r_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 tama01_r_tex[0x200];
#else
u8 tama01_r_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tama01_r/tama01_r_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static Vtx ef_tamaire01_r_v[0x40 / sizeof(Vtx)] ATTRIBUTE_ALIGN(8);
#else
static Vtx ef_tamaire01_r_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/tama01_r/ef_tamaire01_r_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx tama01_model[] ATTRIBUTE_ALIGN(8) = {
gsDPLoadTLUT_Dolphin(15, 16, 1, ef_tamaire01_r_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 32, 32, anime_1_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(ef_tamaire01_r_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 1, 3, 2, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 tama01_w_tex[0x200];
#else
u8 tama01_w_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/tama01_r/tama01_w_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_tama01_r_c(void) {
    pc_load_asset("assets/forestd/tama01_r/ef_tamaire01_r_pal.bin", ef_tamaire01_r_pal, 0x20, 0x4EBBC0, 2, 1);
    pc_load_asset("assets/forestd/tama01_r/ef_tamaire01_r_v.bin", ef_tamaire01_r_v, 0x40, 0x4EBDE0, 2, 2);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
