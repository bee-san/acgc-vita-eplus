#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 logo_do_h_tex[0x1000];
#else
u8 logo_do_h_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/logo_do_h/logo_do_h_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 logo_back_tex[0x400] ATTRIBUTE_ALIGN(32);
#else
static u8 logo_back_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/logo_do_h/logo_back_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx logo_do_v[0x80 / sizeof(Vtx)];
#else
Vtx logo_do_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/logo_do_h/logo_do_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx logo_back_doT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_8b, 32, 32, logo_back_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPVertex(logo_do_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx logo_type_doT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, logo_do_h_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_CLAMP, GX_CLAMP, 0, 0),
gsSPVertex(&logo_do_v[4], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_logo_do_h_c(void) {
    pc_load_asset("assets/forestd/logo_do_h/logo_back_tex.bin", logo_back_tex, 0x400, 0x50B460, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
