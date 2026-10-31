#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 playerRMS_actable[0x30];
#else
u8 playerRMS_actable[] = {
#include "assets/forestd/playerRMS_actable/playerRMS_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
