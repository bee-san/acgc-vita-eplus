#include "bootdata.h"
#include "libforest/gbi_extensions.h"

/* The e+ logo uses two 256x32 I4 textures. */
/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 logo_nin1_tex[0x1000];
#else
u8 logo_nin1_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/bootdata/logo_nin1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 logo_nin2_tex[0x1000];
#else
u8 logo_nin2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/bootdata/logo_nin2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx logo_nin_v[0x80 / sizeof(Vtx)];
#else
Vtx logo_nin_v[] = {
  #include "assets/bootdata/logo_nin_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx logo_ninT_model[] = {
  gsDPLoadTextureBlock_4b_Dolphin(logo_nin1_tex, G_IM_FMT_I, 256, 32, 15, GX_CLAMP, GX_CLAMP, 0, 0),
  gsSPVertex(logo_nin_v, 8, 0),
  gsSPNTrianglesInit_5b(2, 0, 1, 2, 0, 2, 3, 0, 0, 0),
  gsDPLoadTextureBlock_4b_Dolphin(logo_nin2_tex, G_IM_FMT_I, 256, 32, 15, GX_CLAMP, GX_CLAMP, 0, 0),
  gsSPNTrianglesInit_5b(2, 4, 5, 6, 4, 6, 7, 0, 0, 0),
  gsSPEndDisplayList(),
};

