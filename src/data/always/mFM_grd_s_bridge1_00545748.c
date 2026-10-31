#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_grd_s_bridge1_pal[0x20 / sizeof(u16)];
#else
u16 mFM_grd_s_bridge1_pal[] = {
#include "assets/forestd/mFM_grd_s_bridge1_00545748/mFM_grd_s_bridge1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
