#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_next[0x80];
#else
u8 FONT_tex_next[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex_next/FONT_tex_next.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
