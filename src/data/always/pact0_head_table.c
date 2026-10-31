#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pact0_head_table[0xC];
#else
u8 pact0_head_table[] = {
#include "assets/forestd/pact0_head_table/pact0_head_table.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pact0_key_data[0xE4E];
#else
u8 pact0_key_data[] = {
#include "assets/forestd/pact0_head_table/pact0_key_data.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
