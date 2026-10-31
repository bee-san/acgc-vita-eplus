#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pact3_head_table[0xC];
#else
u8 pact3_head_table[] = {
#include "assets/forestd/pact3_head_table/pact3_head_table.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pact3_key_data[0xE6E];
#else
u8 pact3_key_data[] = {
#include "assets/forestd/pact3_head_table/pact3_key_data.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
