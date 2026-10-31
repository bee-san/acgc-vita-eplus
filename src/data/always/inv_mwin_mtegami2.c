#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_mtegami2_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_mtegami2_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_mtegami2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_mtegami_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_mtegami_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_mtegami_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_otegami_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_otegami_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_otegami_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_mtegami2_tex[0x200];
#else
u8 inv_mwin_mtegami2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_mtegami2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_pmtegami2_tex[0x200];
#else
u8 inv_mwin_pmtegami2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_pmtegami2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_mtegami_tex[0x200];
#else
u8 inv_mwin_mtegami_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_mtegami_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_pmtegami_tex[0x200];
#else
u8 inv_mwin_pmtegami_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_pmtegami_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_otegami_tex[0x200];
#else
u8 inv_mwin_otegami_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_otegami_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_potegami_tex[0x200];
#else
u8 inv_mwin_potegami_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_mtegami2/inv_mwin_potegami_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
