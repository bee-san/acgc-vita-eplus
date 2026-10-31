#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_wave1_tex[0x400];
#else
u8 mFM_grd_wave1_tex[] = {
#include "assets/forestd/mFM_grd_wave1/mFM_grd_wave1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
