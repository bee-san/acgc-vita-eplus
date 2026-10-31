#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 player_select4_actable[0x30];
#else
u8 player_select4_actable[] = {
#include "assets/forestd/player_select4_actable/player_select4_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
