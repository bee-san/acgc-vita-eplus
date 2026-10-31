#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_s_tree5_apple_v[0xC0 / sizeof(Vtx)];
#else
Vtx obj_s_tree5_apple_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_s_tree5_apple/obj_s_tree5_apple_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_s_tree5_apple_appleT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPVertex(obj_s_tree5_apple_v, 12, 0),
gsSPNTrianglesInit_5b(6, 0, 1, 2, 0, 2, 3, 4, 5, 6),
gsSPNTriangles_5b(4, 6, 7, 8, 9, 10, 8, 10, 11, 0, 0, 0),
gsSPEndDisplayList(),
};
