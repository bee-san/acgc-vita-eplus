#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_leaf_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_leaf_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_leaf_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_naegi_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_naegi_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_naegi_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_seed_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_seed_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_seed_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_unbrella_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_unbrella_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_unbrella_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_jyuutan_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_jyuutan_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_jyuutan_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u16 inv_mwin_kabe2_pal[0x20 / sizeof(u16)];
#else
u16 inv_mwin_kabe2_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_kabe2_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_leaf_tex[0x200];
#else
u8 inv_mwin_leaf_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_leaf_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_naegi_tex[0x200];
#else
u8 inv_mwin_naegi_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_naegi_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_seed_tex[0x200];
#else
u8 inv_mwin_seed_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_seed_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_unbrella_tex[0x200];
#else
u8 inv_mwin_unbrella_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_unbrella_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_jyuutan_tex[0x200];
#else
u8 inv_mwin_jyuutan_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_jyuutan_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 inv_mwin_kabe_tex[0x200];
#else
u8 inv_mwin_kabe_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/inv_mwin_unbrella/inv_mwin_kabe_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
