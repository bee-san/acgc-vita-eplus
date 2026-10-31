#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 event_notification_actable[0x18];
#else
u8 event_notification_actable[] = {
#include "assets/forestd/event_notification_actable/event_notification_actable.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
