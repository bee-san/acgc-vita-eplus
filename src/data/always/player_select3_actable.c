#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 player_select3_actable[0x30];
#else
u8 player_select3_actable[] = {
#include "assets/forestd/player_select3_actable/player_select3_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
