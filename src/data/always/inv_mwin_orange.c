#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_apple_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_apple_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_apple_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_orange_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_orange_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_orange_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_peach_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_peach_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_peach_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_pear_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_pear_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_pear_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_apple_tex[0x200];
#else
u8 inv_mwin_apple_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_apple_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_orange_tex[0x200];
#else
u8 inv_mwin_orange_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_orange_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_peach_tex[0x200];
#else
u8 inv_mwin_peach_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_peach_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_pear_tex[0x200];
#else
u8 inv_mwin_pear_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_orange/inv_mwin_pear_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
