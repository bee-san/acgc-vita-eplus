#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_obj_a_01_flower_pal[0x480 / sizeof(u16)];
#else
u16 mFM_obj_a_01_flower_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_obj_a_01_flower/mFM_obj_a_01_flower_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_obj_a_01_flower_nuke_pal[0x80 / sizeof(u16)];
#else
u16 mFM_obj_a_01_flower_nuke_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_obj_a_01_flower/mFM_obj_a_01_flower_nuke_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
