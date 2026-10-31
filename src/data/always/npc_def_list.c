#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 npc_def_list[0x808];
#else
u8 npc_def_list[] = {
#include "assets/forestd/npc_def_list/npc_def_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
