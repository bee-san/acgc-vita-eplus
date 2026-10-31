#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pact2_head_table[0xC];
#else
u8 pact2_head_table[] = {
#include "assets/forestd/pact2_head_table/pact2_head_table.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pact2_key_data[0xE72];
#else
u8 pact2_key_data[] = {
#include "assets/forestd/pact2_head_table/pact2_key_data.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
