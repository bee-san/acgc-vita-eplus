#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 pkn_1_pal[0x20 / sizeof(u16)];
#else
u16 pkn_1_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/pkn_1/pkn_1_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pkn_1_tmem_txt[0x680];
#else
u8 pkn_1_tmem_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/pkn_1/pkn_1_tmem_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
