#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_binsen1_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_binsen1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_binsen1/inv_mwin_binsen1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_binsen1_tex[0x200];
#else
u8 inv_mwin_binsen1_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_binsen1/inv_mwin_binsen1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_binsen2_tex[0x200];
#else
u8 inv_mwin_binsen2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_binsen1/inv_mwin_binsen2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_binsen3_tex[0x200];
#else
u8 inv_mwin_binsen3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_binsen1/inv_mwin_binsen3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_binsen4_tex[0x200];
#else
u8 inv_mwin_binsen4_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_binsen1/inv_mwin_binsen4_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
