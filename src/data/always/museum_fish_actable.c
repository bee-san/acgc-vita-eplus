#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 museum_fish_actable[0x30];
#else
u8 museum_fish_actable[] = {
#include "assets/forestd/museum_fish_actable/museum_fish_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
