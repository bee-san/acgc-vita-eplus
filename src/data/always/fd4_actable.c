#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 fd4_actable[0x60];
#else
u8 fd4_actable[] = {
#include "assets/forestd/fd4_actable/fd4_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
