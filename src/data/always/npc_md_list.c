#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 npc_md_list[0x1D8];
#else
u8 npc_md_list[] = {
#include "assets/forestd/npc_md_list/npc_md_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
