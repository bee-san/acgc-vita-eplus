#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_obj_01_zassou_pal[0x120 / sizeof(u16)];
#else
u16 mFM_obj_01_zassou_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_obj_01_zassou/mFM_obj_01_zassou_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_obj_01_zassou_nuke_pal[0x20 / sizeof(u16)];
#else
u16 mFM_obj_01_zassou_nuke_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mFM_obj_01_zassou/mFM_obj_01_zassou_nuke_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
