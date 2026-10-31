#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 playerRM_actable[0x30];
#else
u8 playerRM_actable[] = {
#include "assets/forestd/playerRM_actable/playerRM_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
