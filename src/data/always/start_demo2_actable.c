#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 start_demo2_actable[0x60];
#else
u8 start_demo2_actable[] = {
#include "assets/forestd/start_demo2_actable/start_demo2_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
