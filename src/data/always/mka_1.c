#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mka_1_pal[0x20 / sizeof(u16)];
#else
u16 mka_1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mka_1/mka_1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mka_1_tmem_txt[0x480];
#else
u8 mka_1_tmem_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/mka_1/mka_1_tmem_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
