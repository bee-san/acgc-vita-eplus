#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_hitodama_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_hitodama_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_hitodama/inv_mwin_hitodama_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hitodama1_tex[0x200];
#else
u8 inv_mwin_hitodama1_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_hitodama/inv_mwin_hitodama1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hitodama2_tex[0x200];
#else
u8 inv_mwin_hitodama2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_hitodama/inv_mwin_hitodama2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hitodama3_tex[0x200];
#else
u8 inv_mwin_hitodama3_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_hitodama/inv_mwin_hitodama3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hitodama4_tex[0x200];
#else
u8 inv_mwin_hitodama4_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_hitodama/inv_mwin_hitodama4_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hitodama5_tex[0x200];
#else
u8 inv_mwin_hitodama5_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_hitodama/inv_mwin_hitodama5_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
