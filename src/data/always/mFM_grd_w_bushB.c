#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_bushB_tex[0x400];
#else
u8 mFM_grd_w_bushB_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_bushB/mFM_grd_w_bushB_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_bushB_2_tex[0x400];
#else
u8 mFM_grd_w_bushB_2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_bushB/mFM_grd_w_bushB_2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_w_bushB_3_tex[0x400];
#else
u8 mFM_grd_w_bushB_3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_w_bushB/mFM_grd_w_bushB_3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
