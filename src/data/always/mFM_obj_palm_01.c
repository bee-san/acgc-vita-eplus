#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_obj_palm_01_pal[0x1C0 / sizeof(u16)];
#else
u16 mFM_obj_palm_01_pal[] = {
#include "assets/forestd/mFM_obj_palm_01/mFM_obj_palm_01_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
