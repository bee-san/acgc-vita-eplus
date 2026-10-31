#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 museum_entrance_actable[0x48];
#else
u8 museum_entrance_actable[] = {
#include "assets/forestd/museum_entrance_actable/museum_entrance_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
