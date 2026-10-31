/* Native definitions for GAEJ01_01 data that the decomp leaves in DOL objects. */
#include "types.h"
#include "zurumode.h"
#include "boot.h"

/* Original .bss objects: config/GAEJ01_01/symbols.txt. */
s32 zurumode_flag;
void (*zurumode_onFaultCallback)(void* param);

/* MSL's binary32 maximum, used through sys_math.h's float alias. */
u32 __float_max[] = { 0x7f7fffffU };
