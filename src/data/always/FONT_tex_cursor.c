#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_cursor[0x80];
#else
u8 FONT_tex_cursor[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex_cursor/FONT_tex_cursor.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
