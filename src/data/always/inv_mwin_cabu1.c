#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_cabu1_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_cabu1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_cabu1/inv_mwin_cabu1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_cabu1_tex[0x200];
#else
u8 inv_mwin_cabu1_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_cabu1/inv_mwin_cabu1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_cabu2_tex[0x200];
#else
u8 inv_mwin_cabu2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_cabu1/inv_mwin_cabu2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_cabu3_tex[0x200];
#else
u8 inv_mwin_cabu3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_cabu1/inv_mwin_cabu3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
