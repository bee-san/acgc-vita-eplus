#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 title_demo_actable[0x180];
#else
u8 title_demo_actable[] = {
#include "assets/forestd/title_demo_actable/title_demo_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
