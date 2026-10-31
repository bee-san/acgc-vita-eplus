#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_ono_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_ono_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_ono_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_scoop_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_scoop_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_scoop_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_turi_tex_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_turi_tex_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_turi_tex_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_mushi_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_mushi_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_mushi_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_ono_tex[0x200];
#else
u8 inv_mwin_ono_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_ono_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_scoop_tex[0x200];
#else
u8 inv_mwin_scoop_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_scoop_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_turi_tex[0x200];
#else
u8 inv_mwin_turi_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_turi_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_mushi_tex[0x200];
#else
u8 inv_mwin_mushi_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_scoop/inv_mwin_mushi_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
