#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 icon_medicin_pal[0x20 / sizeof(u16)];
#else
u16 icon_medicin_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/icon_medicin/icon_medicin_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 icon_medicin_tex[0x200];
#else
u8 icon_medicin_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/icon_medicin/icon_medicin_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
