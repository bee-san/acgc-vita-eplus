#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_s_bridge2_tex[0x800];
#else
u8 mFM_grd_s_bridge2_tex[] = {
#include "assets/forestd/mFM_grd_s_bridge2_005487A0/mFM_grd_s_bridge2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_s_bridge2_2_tex[0x800];
#else
u8 mFM_grd_s_bridge2_2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_s_bridge2_005487A0/mFM_grd_s_bridge2_2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_s_bridge2_3_tex[0x800];
#else
u8 mFM_grd_s_bridge2_3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_grd_s_bridge2_005487A0/mFM_grd_s_bridge2_3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
