#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_nuts_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_nuts_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_nuts/inv_mwin_nuts_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_nuts_tex[0x200];
#else
u8 inv_mwin_nuts_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_nuts/inv_mwin_nuts_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
