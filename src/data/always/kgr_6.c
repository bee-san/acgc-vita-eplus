#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 kgr_6_pal[0x20 / sizeof(u16)];
#else
u16 kgr_6_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye1_TA_tex_txt[0x100];
#else
u8 kgr_6_eye1_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye1_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye2_TA_tex_txt[0x100];
#else
u8 kgr_6_eye2_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye2_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye3_TA_tex_txt[0x100];
#else
u8 kgr_6_eye3_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye3_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye4_TA_tex_txt[0x100];
#else
u8 kgr_6_eye4_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye4_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye5_TA_tex_txt[0x100];
#else
u8 kgr_6_eye5_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye5_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye6_TA_tex_txt[0x100];
#else
u8 kgr_6_eye6_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye6_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye7_TA_tex_txt[0x100];
#else
u8 kgr_6_eye7_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye7_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_eye8_TA_tex_txt[0x100];
#else
u8 kgr_6_eye8_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_eye8_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kgr_6_tmem_txt[0x440];
#else
u8 kgr_6_tmem_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/kgr_6/kgr_6_tmem_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
