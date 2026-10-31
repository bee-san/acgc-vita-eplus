#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 playerRMM_actable[0x30];
#else
u8 playerRMM_actable[] = {
#include "assets/forestd/playerRMM_actable/playerRMM_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
