#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 data_combi_table[0x8A6];
#else
u8 data_combi_table[] = {
#include "assets/forestd/data_combi_table/data_combi_table.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 data_combi_table_number[0x4];
#else
u8 data_combi_table_number[] = {
#include "assets/forestd/data_combi_table/data_combi_table_number.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
