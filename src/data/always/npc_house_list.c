#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 npc_house_list[0x808];
#else
u8 npc_house_list[] = {
#include "assets/forestd/npc_house_list/npc_house_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
