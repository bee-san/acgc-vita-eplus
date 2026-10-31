#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 fd_npc_land_actable[0x60];
#else
u8 fd_npc_land_actable[] = {
#include "assets/forestd/fd_npc_land_actable/fd_npc_land_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
