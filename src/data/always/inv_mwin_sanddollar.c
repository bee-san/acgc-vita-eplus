#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_hiougi_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_hiougi_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hiougi_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_hirako_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_hirako_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hirako_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_hone_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_hone_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hone_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_hora_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_hora_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hora_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_hoshida_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_hoshida_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hoshida_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_sanddollar_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_sanddollar_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_sanddollar_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_sango_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_sango_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_sango_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_syako_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_syako_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_syako_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hiougi_tex[0x200];
#else
u8 inv_mwin_hiougi_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hiougi_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hirako_tex[0x200];
#else
u8 inv_mwin_hirako_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hirako_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hone_tex[0x200];
#else
u8 inv_mwin_hone_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hone_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hora_tex[0x200];
#else
u8 inv_mwin_hora_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hora_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_hoshida_tex[0x200];
#else
u8 inv_mwin_hoshida_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_hoshida_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_sanddollar_tex[0x200];
#else
u8 inv_mwin_sanddollar_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_sanddollar_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_sango_tex[0x200];
#else
u8 inv_mwin_sango_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_sango_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_syako_tex[0x200];
#else
u8 inv_mwin_syako_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_sanddollar/inv_mwin_syako_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
