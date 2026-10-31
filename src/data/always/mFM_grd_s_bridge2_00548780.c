#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_grd_s_bridge2_pal[0x20 / sizeof(u16)];
#else
u16 mFM_grd_s_bridge2_pal[] = {
#include "assets/forestd/mFM_grd_s_bridge2_00548780/mFM_grd_s_bridge2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
