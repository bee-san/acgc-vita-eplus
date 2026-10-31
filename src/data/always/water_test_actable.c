#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 water_test_actable[0x18];
#else
u8 water_test_actable[] = {
#include "assets/forestd/water_test_actable/water_test_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
