#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 museum_fossil_actable[0x30];
#else
u8 museum_fossil_actable[] = {
#include "assets/forestd/museum_fossil_actable/museum_fossil_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
