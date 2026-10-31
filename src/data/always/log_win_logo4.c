#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 log_win_logo4_tex[0x400];
#else
u8 log_win_logo4_tex[] = {
#include "assets/forestd/log_win_logo4/log_win_logo4_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
