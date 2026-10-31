#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 mMP_house_pos_list[0x978];
#else
u8 mMP_house_pos_list[] = {
#include "assets/forestd/mMP_house_pos_list/mMP_house_pos_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
