#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 hnw_face[0x20 / sizeof(u16)];
#else
u8 hnw_face[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/hnw_face/hnw_face.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 hnw_tmem_txt[0x800];
#else
u8 hnw_tmem_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/hnw_face/hnw_tmem_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
