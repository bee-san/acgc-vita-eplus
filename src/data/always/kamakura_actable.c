#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 kamakura_actable[0x30];
#else
u8 kamakura_actable[] = {
#include "assets/forestd/kamakura_actable/kamakura_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
