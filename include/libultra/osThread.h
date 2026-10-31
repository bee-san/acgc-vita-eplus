#ifndef LOS_THREAD_H
#define LOS_THREAD_H

#include "types.h"
#include "dolphin/os/OSThread.h"

typedef s32 OSPri;
typedef s32 OSId;

#ifdef __cplusplus
extern "C" {
#endif

OSId osGetThreadId(OSThread*);
void osYieldThread(void);
BOOL osIsTerminatedThread(OSThread*);

#ifdef __cplusplus
}
#endif

#endif
