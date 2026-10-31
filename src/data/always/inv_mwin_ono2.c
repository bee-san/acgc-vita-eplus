#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_ono2_tex[0x200];
#else
u8 inv_mwin_ono2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ono2/inv_mwin_ono2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_ono3_tex[0x200];
#else
u8 inv_mwin_ono3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ono2/inv_mwin_ono3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
