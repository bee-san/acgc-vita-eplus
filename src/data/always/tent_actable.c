#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 tent_actable[0x30];
#else
u8 tent_actable[] = {
#include "assets/forestd/tent_actable/tent_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
