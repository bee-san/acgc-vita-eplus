#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 post_office_actable[0x30];
#else
u8 post_office_actable[] = {
#include "assets/forestd/post_office_actable/post_office_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
