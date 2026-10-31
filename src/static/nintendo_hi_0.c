#include "nintendo_hi_0.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 nintendo_hi_0[0x9900];
#else
u8 nintendo_hi_0[] ATTRIBUTE_ALIGN(32) = {
#include "assets/nintendo_hi_0.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
