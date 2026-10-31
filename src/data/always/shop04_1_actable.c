#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 shop04_1_actable[0x48];
#else
u8 shop04_1_actable[] = {
#include "assets/forestd/shop04_1_actable/shop04_1_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
