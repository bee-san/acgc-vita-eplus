#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 needlework_actable[0x60];
#else
u8 needlework_actable[] = {
#include "assets/forestd/needlework_actable/needlework_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
