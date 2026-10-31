#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 log_win_logo3_tex[0x400];
#else
u8 log_win_logo3_tex[] = {
#include "assets/forestd/log_win_logo3/log_win_logo3_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
