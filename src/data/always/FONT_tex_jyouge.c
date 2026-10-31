#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 FONT_tex_jyouge[0x80];
#else
u8 FONT_tex_jyouge[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/FONT_tex_jyouge/FONT_tex_jyouge.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
