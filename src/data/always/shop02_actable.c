#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 shop02_actable[0x48];
#else
u8 shop02_actable[] = {
#include "assets/forestd/shop02_actable/shop02_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
