#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_beach_pal[0x180 / sizeof(u16)];
#else
u16 mFM_beach_pal[] = {
#include "assets/forestd/mFM_beach/mFM_beach_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_beach_nuke_s_pal[0x20 / sizeof(u16)];
#else
u16 mFM_beach_nuke_s_pal[] = {
#include "assets/forestd/mFM_beach/mFM_beach_nuke_s_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_beach_nuke_w_pal[0x20 / sizeof(u16)];
#else
u16 mFM_beach_nuke_w_pal[] = {
#include "assets/forestd/mFM_beach/mFM_beach_nuke_w_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
