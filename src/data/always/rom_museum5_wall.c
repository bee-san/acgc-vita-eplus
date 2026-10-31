#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/mbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u16 rom_museum5_wall_pal[0x20 / sizeof(u16)] ATTRIBUTE_ALIGN(32);
#else
static u16 rom_museum5_wall_pal[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/rom_museum5_wall/rom_museum5_wall_pal.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 rom_museum5_wallA_tex[0x800] ATTRIBUTE_ALIGN(32);
#else
static u8 rom_museum5_wallA_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/rom_museum5_wall/rom_museum5_wallA_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx rom_museum5_wall_v[0x70 / sizeof(Vtx)];
#else
Vtx rom_museum5_wall_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/rom_museum5_wall/rom_museum5_wall_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx rom_museum5_wall_model[] ATTRIBUTE_ALIGN(8) = {
gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON),
gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED),
gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_ZB_XLU_SURF2),
gsDPLoadTLUT_Dolphin(15, 16, 1, rom_museum5_wall_pal),
gsDPSetTextureImage_Dolphin(G_IM_FMT_CI, G_IM_SIZ_4b, 64, 64, rom_museum5_wallA_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_REPEAT, GX_REPEAT, 0, 0),
gsSPLoadGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH | G_DECAL_LEQUAL),
gsSPVertex(rom_museum5_wall_v, 7, 0),
gsSPNTrianglesInit_5b(5, 0, 1, 2, 0, 3, 1, 4, 2, 5),
gsSPNTriangles_5b(2, 6, 5, 2, 1, 6, 0, 0, 0, 0, 0, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_rom_museum5_wall_c(void) {
    pc_load_asset("assets/forestd/rom_museum5_wall/rom_museum5_wall_pal.bin", rom_museum5_wall_pal, 0x20, 0x60EBA0, 2, 1);
    pc_load_asset("assets/forestd/rom_museum5_wall/rom_museum5_wallA_tex.bin", rom_museum5_wallA_tex, 0x800, 0x60EBC0, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
