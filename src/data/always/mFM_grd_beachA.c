#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_beachA_tex[0x400];
#else
u8 mFM_grd_beachA_tex[] = {
#include "assets/forestd/mFM_grd_beachA/mFM_grd_beachA_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
