#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 obj_b_hole_pal[0x20 / sizeof(u16)];
#else
u16 obj_b_hole_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/hole/obj_b_hole_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 obj_g_hole_pal[0x20 / sizeof(u16)];
#else
u16 obj_g_hole_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/hole/obj_g_hole_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
