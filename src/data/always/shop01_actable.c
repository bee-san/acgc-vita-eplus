#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 shop01_actable[0x48];
#else
u8 shop01_actable[] = {
#include "assets/forestd/shop01_actable/shop01_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
