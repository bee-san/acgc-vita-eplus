#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji0_tex_rgb_i4[0x80];
#else
u8 des_win_suuji0_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji0_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji1_tex_rgb_i4[0x80];
#else
u8 des_win_suuji1_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji1_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji2_tex_rgb_i4[0x80];
#else
u8 des_win_suuji2_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji2_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji3_tex_rgb_i4[0x80];
#else
u8 des_win_suuji3_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji3_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji4_tex_rgb_i4[0x80];
#else
u8 des_win_suuji4_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji4_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji5_tex_rgb_i4[0x80];
#else
u8 des_win_suuji5_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji5_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji6_tex_rgb_i4[0x80];
#else
u8 des_win_suuji6_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji6_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji7_tex_rgb_i4[0x80];
#else
u8 des_win_suuji7_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji7_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji8_tex_rgb_i4[0x80];
#else
u8 des_win_suuji8_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji8_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji9_tex_rgb_i4[0x80];
#else
u8 des_win_suuji9_tex_rgb_i4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji9_tex_rgb_i4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx des_suuji_v[0x100 / sizeof(Vtx)];
#else
Vtx des_suuji_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_suuji_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 des_win_suuji_before[0x28];
#else
u8 des_win_suuji_before[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/des_win_suuji0_tex_rgb_i4/des_win_suuji_before.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx des_win_suuji1_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, anime_1_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(des_suuji_v, 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 2, 3, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx des_win_suuji2_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, anime_2_txt),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&des_suuji_v[4], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 2, 3, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx des_win_suuji3_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, des_win_suuji1_tex_rgb_i4),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&des_suuji_v[8], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 2, 3, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

Gfx des_win_suuji4_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, des_win_suuji6_tex_rgb_i4),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&des_suuji_v[12], 4, 0),
gsSPNTrianglesInit_5b(2, 0, 1, 2, 2, 3, 0, 0, 0, 0),
gsSPEndDisplayList(),
};
