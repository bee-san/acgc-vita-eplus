#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 BOY_part_data[0x87];
#else
u8 BOY_part_data[] = {
#include "assets/forestd/BOY_part_data/BOY_part_data.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
