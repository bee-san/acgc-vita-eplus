#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 npcRoom001_actable[0x18];
#else
u8 npcRoom001_actable[] = {
#include "assets/forestd/npcRoom001_actable/npcRoom001_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
