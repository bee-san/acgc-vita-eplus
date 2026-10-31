#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_aki_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_aki_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro/inv_mwin_aki_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_fukubukuro_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_fukubukuro_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro/inv_mwin_fukubukuro_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_kutu_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_kutu_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro/inv_mwin_kutu_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_akikan_tex[0x200];
#else
u8 inv_mwin_akikan_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro/inv_mwin_akikan_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_fukubukuro_tex[0x200];
#else
u8 inv_mwin_fukubukuro_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro/inv_mwin_fukubukuro_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_taiya_tex[0x200];
#else
u8 inv_mwin_taiya_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro/inv_mwin_taiya_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_kutu_tex[0x200];
#else
u8 inv_mwin_kutu_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro/inv_mwin_kutu_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
