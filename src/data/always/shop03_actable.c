#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 shop03_actable[0x48];
#else
u8 shop03_actable[] = {
#include "assets/forestd/shop03_actable/shop03_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
