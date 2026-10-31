#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 buggy_actable[0x30];
#else
u8 buggy_actable[] = {
#include "assets/forestd/buggy_actable/buggy_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
