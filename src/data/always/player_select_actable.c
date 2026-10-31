#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 player_select_actable[0x30];
#else
u8 player_select_actable[] = {
#include "assets/forestd/player_select_actable/player_select_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
