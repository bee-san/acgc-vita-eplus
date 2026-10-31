#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_cliff_pal[0x180 / sizeof(u16)];
#else
u16 mFM_cliff_pal[] = {
#include "assets/forestd/mFM_cliff/mFM_cliff_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_cliff_nuke_s_pal[0x20 / sizeof(u16)];
#else
u16 mFM_cliff_nuke_s_pal[] = {
#include "assets/forestd/mFM_cliff/mFM_cliff_nuke_s_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_cliff_nuke_w_pal[0x20 / sizeof(u16)];
#else
u16 mFM_cliff_nuke_w_pal[] = {
#include "assets/forestd/mFM_cliff/mFM_cliff_nuke_w_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
