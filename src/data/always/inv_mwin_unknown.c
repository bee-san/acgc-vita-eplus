#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_unknown_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_unknown_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unknown/inv_mwin_unknown_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_unknown_tex[0x200];
#else
u8 inv_mwin_unknown_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unknown/inv_mwin_unknown_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
