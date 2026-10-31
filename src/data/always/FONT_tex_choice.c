#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_choice[0x80];
#else
u8 FONT_tex_choice[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex_choice/FONT_tex_choice.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
