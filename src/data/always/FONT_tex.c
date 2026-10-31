#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_font1[0x18000];
#else
u8 FONT_tex_font1[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex/FONT_tex_font1.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_font2[0x18000];
#else
u8 FONT_tex_font2[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex/FONT_tex_font2.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_font3[0x18000];
#else
u8 FONT_tex_font3[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex/FONT_tex_font3.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
