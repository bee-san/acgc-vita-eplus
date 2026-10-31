#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_ana_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_ana_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ana/inv_mwin_ana_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_onpu_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_onpu_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ana/inv_mwin_onpu_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_ana_tex[0x200];
#else
u8 inv_mwin_ana_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ana/inv_mwin_ana_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_onpu_tex[0x200];
#else
u8 inv_mwin_onpu_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ana/inv_mwin_onpu_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 icon_music_live1_pal[0x20 / sizeof(u16)];
#else
u16 icon_music_live1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ana/icon_music_live1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 icon_music_live1_tex[0x200];
#else
u8 icon_music_live1_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_ana/icon_music_live1_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
