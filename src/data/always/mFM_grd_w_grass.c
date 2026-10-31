#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_grass_tex[0x200];
#else
u8 mFM_grd_w_grass_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_grass/mFM_grd_w_grass_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_grass_2_tex[0x200];
#else
u8 mFM_grd_w_grass_2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_grass/mFM_grd_w_grass_2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_grass_3_tex[0x200];
#else
u8 mFM_grd_w_grass_3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_grass/mFM_grd_w_grass_3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
