#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_water2_tex[0x200];
#else
u8 mFM_grd_water2_tex[] = {
#include "assets/forestd/mFM_grd_water2/mFM_grd_water2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
