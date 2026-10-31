#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 npc_grow_list[0x101];
#else
u8 npc_grow_list[] = {
#include "assets/forestd/npc_grow_list/npc_grow_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
