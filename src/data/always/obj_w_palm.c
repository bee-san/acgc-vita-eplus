#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_w_palm_leaf_tex_txt[0x800];
#else
u8 obj_w_palm_leaf_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_w_palm/obj_w_palm_leaf_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_w_palm_cutS_tex_txt[0x200];
#else
u8 obj_w_palm_cutS_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_w_palm/obj_w_palm_cutS_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 obj_w_palm_cutL_tex_txt[0x600];
#else
u8 obj_w_palm_cutL_tex_txt[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/obj_w_palm/obj_w_palm_cutL_tex_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
