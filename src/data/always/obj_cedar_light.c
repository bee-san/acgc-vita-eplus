#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 obj_cedar_light_pal[0x20 / sizeof(u16)];
#else
u16 obj_cedar_light_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_cedar_light/obj_cedar_light_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_w_cedar_leaf_tex_txt[0x800];
#else
u8 obj_w_cedar_leaf_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_cedar_light/obj_w_cedar_leaf_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_w_cedar_cutS_tex_txt[0x200];
#else
u8 obj_w_cedar_cutS_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_cedar_light/obj_w_cedar_cutS_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_w_cedar_cutL_tex_txt[0x600];
#else
u8 obj_w_cedar_cutL_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_cedar_light/obj_w_cedar_cutL_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_x_cedar_light_tex_txt[0x200];
#else
u8 obj_x_cedar_light_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_cedar_light/obj_x_cedar_light_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
