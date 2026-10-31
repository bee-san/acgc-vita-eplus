#include "version.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern char __Creator__[0xC];
#else
char __Creator__[] = {
#include "assets/__Creator__.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern char __DateTime__[0x12];
#else
char __DateTime__[] = {
#include "assets/__DateTime__.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */


