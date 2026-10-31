#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_water1_tex[0x200];
#else
u8 mFM_grd_water1_tex[] = {
#include "assets/forestd/mFM_grd_water1/mFM_grd_water1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
