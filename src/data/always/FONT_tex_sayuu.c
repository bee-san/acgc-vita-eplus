#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_sayuu[0x80];
#else
u8 FONT_tex_sayuu[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex_sayuu/FONT_tex_sayuu.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
