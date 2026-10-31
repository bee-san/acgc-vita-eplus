#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 start_demo1_actable[0x60];
#else
u8 start_demo1_actable[] = {
#include "assets/forestd/start_demo1_actable/start_demo1_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
