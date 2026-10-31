#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 fd2_actable[0xC0];
#else
u8 fd2_actable[] = {
#include "assets/forestd/fd2_actable/fd2_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
