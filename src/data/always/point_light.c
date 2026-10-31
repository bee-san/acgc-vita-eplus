#include "types.h"
#include "PR/mbi.h"

extern u8 elf_layA0_txt[];

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx point_light_v[0x40 / sizeof(Vtx)];
#else
Vtx point_light_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/point_light/point_light_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx point_light_init_model[] ATTRIBUTE_ALIGN(8) = {
gsDPSetTextureImage(G_IM_FMT_I, G_IM_SIZ_16b, 1, elf_layA0_txt),
gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_MIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 5, G_TX_NOLOD),
gsDPLoadSync(),
gsDPLoadBlock(G_TX_LOADTILE, 0, 0, 1023, 512),
gsDPPipeSync(),
gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b, 4, 0, G_TX_RENDERTILE, 0, G_TX_MIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_MIRROR | G_TX_WRAP, 5, G_TX_NOLOD),
gsDPSetTileSize(G_TX_RENDERTILE, 0, 0, 124, 252),
gsSPEndDisplayList(),
};

Gfx point_light_model[] ATTRIBUTE_ALIGN(8) = {
gsSPMatrix(117440512, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW),
gsSPVertex(point_light_v, 4, 0),
gsSP2Triangles(2, 1, 0, 0, 3, 2, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 elf_layA0_txt[0x800];
#else
u8 elf_layA0_txt[] = {
#include "assets/forestd/point_light/elf_layA0_txt.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
