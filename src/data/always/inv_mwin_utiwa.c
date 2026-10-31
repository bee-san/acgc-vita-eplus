#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_utiwa_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_utiwa_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/inv_mwin_utiwa_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_kazaguruma_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_kazaguruma_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/inv_mwin_kazaguruma_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_fuusen_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_fuusen_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/inv_mwin_fuusen_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_utiwa_tex[0x200];
#else
u8 inv_mwin_utiwa_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/inv_mwin_utiwa_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_kazaguruma_tex[0x200];
#else
u8 inv_mwin_kazaguruma_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/inv_mwin_kazaguruma_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_fuusen_tex[0x200];
#else
u8 inv_mwin_fuusen_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/inv_mwin_fuusen_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 icon_cracker_pal[0x20 / sizeof(u16)];
#else
u16 icon_cracker_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/icon_cracker_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 icon_cracker_tex[0x200];
#else
u8 icon_cracker_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_utiwa/icon_cracker_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
