#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_earth_tex[0x800];
#else
u8 mFM_grd_w_earth_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_earth/mFM_grd_w_earth_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_earth_2_tex[0x800];
#else
u8 mFM_grd_w_earth_2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_earth/mFM_grd_w_earth_2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_earth_3_tex[0x800];
#else
u8 mFM_grd_w_earth_3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_earth/mFM_grd_w_earth_3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
