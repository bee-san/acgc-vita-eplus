#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mFM_grd_beachB_tex[0x100];
#else
u8 mFM_grd_beachB_tex[] = {
#include "assets/forestd/mFM_grd_beachB/mFM_grd_beachB_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
