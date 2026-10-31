#ifndef BOOTDATA_H
#define BOOTDATA_H

#include "types.h"
#include "PR/gbi.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LOGO_COLOR_R 0
#define LOGO_COLOR_G 70
#define LOGO_COLOR_B 255

extern Gfx gam_win1_winT_model[];
extern Gfx gam_win2_winT_model[];

extern Gfx gam_win1_cursor_model[];

extern Gfx gam_win1_moji_model[];
extern Gfx gam_win1_moji2_model[];
extern Gfx gam_win1_moji3_model[];

extern Gfx gam_win2_moji_model[];
extern Gfx gam_win3_moji_model[];

extern u8 logo_nin1_tex[];
extern u8 logo_nin2_tex[];
extern Vtx logo_nin_v[];
extern Gfx logo_ninT_model[];

#ifdef __cplusplus
}
#endif

#endif
