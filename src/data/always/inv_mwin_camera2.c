#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_camera2_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_camera2_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_camera2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_hankati_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_hankati_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_hankati_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_megane_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_megane_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_megane_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_tokei_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_tokei_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_tokei_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_camera_tex[0x200];
#else
u8 inv_mwin_camera_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_camera_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hankati_tex[0x200];
#else
u8 inv_mwin_hankati_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_hankati_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_megane_tex[0x200];
#else
u8 inv_mwin_megane_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_megane_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_tokei_tex[0x200];
#else
u8 inv_mwin_tokei_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/inv_mwin_tokei_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 icon_q_tegami_pal[0x20 / sizeof(u16)];
#else
u16 icon_q_tegami_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/icon_q_tegami_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 icon_q_tegami_tex[0x200];
#else
u8 icon_q_tegami_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_camera2/icon_q_tegami_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
