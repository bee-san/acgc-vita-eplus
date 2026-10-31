#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 fgout_actable[0x18];
#else
u8 fgout_actable[] = {
#include "assets/forestd/fgout_actable/fgout_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
