#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_fukubukuro2_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_fukubukuro2_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro2_tex_rgb_ci4/inv_mwin_fukubukuro2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_fukubukuro2_tex_rgb_ci4_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_fukubukuro2_tex_rgb_ci4_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro2_tex_rgb_ci4/inv_mwin_fukubukuro2_tex_rgb_ci4_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_fukubukuro_tex_rgb_ci4[0x200];
#else
u8 inv_mwin_fukubukuro_tex_rgb_ci4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro2_tex_rgb_ci4/inv_mwin_fukubukuro_tex_rgb_ci4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_fukubukuro2_tex_rgb_ci4[0x200];
#else
u8 inv_mwin_fukubukuro2_tex_rgb_ci4[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_fukubukuro2_tex_rgb_ci4/inv_mwin_fukubukuro2_tex_rgb_ci4.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
