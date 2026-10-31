#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 police_box_actable[0x30];
#else
u8 police_box_actable[] = {
#include "assets/forestd/police_box_actable/police_box_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
