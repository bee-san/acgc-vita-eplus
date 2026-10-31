#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 fd0_actable[0x78];
#else
u8 fd0_actable[] = {
#include "assets/forestd/fd0_actable/fd0_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
