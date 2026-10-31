#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 reset_house_actable[0x48];
#else
u8 reset_house_actable[] = {
#include "assets/forestd/reset_house_actable/reset_house_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
