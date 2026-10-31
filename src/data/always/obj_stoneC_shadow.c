#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx obj_stoneC_shadow_v[0xC0 / sizeof(Vtx)];
#else
Vtx obj_stoneC_shadow_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/obj_stoneC_shadow/obj_stoneC_shadow_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx obj_stoneC_shadowT_gfx_model[] ATTRIBUTE_ALIGN(8) = {
gsSPNTrianglesInit_5b(10, 0, 1, 2, 0, 2, 3, 4, 5, 6),
gsSPNTriangles_5b(4, 6, 7, 8, 9, 5, 8, 5, 4, 3, 2, 9),
gsSPNTriangles_5b(3, 9, 8, 7, 6, 10, 7, 10, 11, 0, 0, 0),
gsSPEndDisplayList(),
};
