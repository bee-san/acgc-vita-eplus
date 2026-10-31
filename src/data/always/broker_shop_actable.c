#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 broker_shop_actable[0x48];
#else
u8 broker_shop_actable[] = {
#include "assets/forestd/broker_shop_actable/broker_shop_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
