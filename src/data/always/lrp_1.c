#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 lrp_1_pal[0x20 / sizeof(u16)];
#else
u16 lrp_1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 lrp_2_pal[0x20 / sizeof(u16)];
#else
u16 lrp_2_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye1_TA_tex_txt[0x100];
#else
u8 lrp_1_eye1_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye1_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye2_TA_tex_txt[0x100];
#else
u8 lrp_1_eye2_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye2_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye3_TA_tex_txt[0x100];
#else
u8 lrp_1_eye3_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye3_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye4_TA_tex_txt[0x100];
#else
u8 lrp_1_eye4_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye4_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye5_TA_tex_txt[0x100];
#else
u8 lrp_1_eye5_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye5_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye6_TA_tex_txt[0x100];
#else
u8 lrp_1_eye6_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye6_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye7_TA_tex_txt[0x100];
#else
u8 lrp_1_eye7_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye7_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_eye8_TA_tex_txt[0x100];
#else
u8 lrp_1_eye8_TA_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_eye8_TA_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 lrp_1_tmem_txt[0x540];
#else
u8 lrp_1_tmem_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/lrp_1/lrp_1_tmem_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
