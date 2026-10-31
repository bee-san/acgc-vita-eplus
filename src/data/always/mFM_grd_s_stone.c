#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_s_stone_tex[0x800];
#else
u8 mFM_grd_s_stone_tex[] = {
#include "assets/forestd/mFM_grd_s_stone/mFM_grd_s_stone_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_s_stone_2_tex[0x800];
#else
u8 mFM_grd_s_stone_2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_s_stone/mFM_grd_s_stone_2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_s_stone_3_tex[0x800];
#else
u8 mFM_grd_s_stone_3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_s_stone/mFM_grd_s_stone_3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
