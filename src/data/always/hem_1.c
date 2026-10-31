#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 hem_1_pal[0x20 / sizeof(u16)];
#else
u16 hem_1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/hem_1/hem_1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 hem_1_tmem_txt[0x740];
#else
u8 hem_1_tmem_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/hem_1/hem_1_tmem_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
