#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 museum_insect_actable[0x30];
#else
u8 museum_insect_actable[] = {
#include "assets/forestd/museum_insect_actable/museum_insect_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
