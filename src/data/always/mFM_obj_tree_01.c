#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 mFM_obj_tree_01_pal_dol[0x1C0 / sizeof(u16)];
#else
u8 mFM_obj_tree_01_pal_dol[] = {
#include "assets/forestd/mFM_obj_tree_01/mFM_obj_tree_01_pal_dol.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
