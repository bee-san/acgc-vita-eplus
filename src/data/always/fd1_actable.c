#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 fd1_actable[0x108];
#else
u8 fd1_actable[] = {
#include "assets/forestd/fd1_actable/fd1_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
