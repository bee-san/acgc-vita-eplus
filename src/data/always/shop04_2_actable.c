#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 shop04_2_actable[0x60];
#else
u8 shop04_2_actable[] = {
#include "assets/forestd/shop04_2_actable/shop04_2_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
