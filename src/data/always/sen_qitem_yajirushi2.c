#include "types.h"
#include "libforest/gbi_extensions.h"
#include "PR/gbi.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 sen_qitem_kage_tex[0x400] ATTRIBUTE_ALIGN(32);
#else
static u8 sen_qitem_kage_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_qitem_kage_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 sen_win_yaji2_tex[0x100] ATTRIBUTE_ALIGN(32);
#else
static u8 sen_win_yaji2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_win_yaji2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 sen_qitem_waku_tex[0x800] ATTRIBUTE_ALIGN(32);
#else
static u8 sen_qitem_waku_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_qitem_waku_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 sen_itemw_yaji2_tex[0x100] ATTRIBUTE_ALIGN(32);
#else
static u8 sen_itemw_yaji2_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_itemw_yaji2_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 sen_qitem_yajirushi[0x80];
#else
u8 sen_qitem_yajirushi[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_qitem_yajirushi.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 sen_qitem_yajirushi2[0x100];
#else
u8 sen_qitem_yajirushi2[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_qitem_yajirushi2.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 sen_itemw_yaji_tex[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 sen_itemw_yaji_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_itemw_yaji_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
static u8 sen_item2_yaji_tex[0x80] ATTRIBUTE_ALIGN(32);
#else
static u8 sen_item2_yaji_tex[] ATTRIBUTE_ALIGN(32) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_item2_yaji_tex.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern Vtx sen_qitem_v[0x200 / sizeof(Vtx)];
#else
Vtx sen_qitem_v[] ATTRIBUTE_ALIGN(8) = {
#include "assets/forestd/sen_qitem_yajirushi2/sen_qitem_v.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

Gfx sen_qitem_kage_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0),
gsDPSetPrimColor(0, 255, 30, 20, 20, 160),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 64, 32, sen_qitem_kage_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(sen_qitem_v, 4, 0),
gsSP2Triangles(0, 1, 2, 0, 3, 0, 2, 0),
gsSPEndDisplayList(),
};

Gfx sen_qitem_yajirushi3_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0),
gsDPSetPrimColor(0, 255, 210, 165, 60, 255),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, sen_itemw_yaji_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&sen_qitem_v[4], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 3, 0, 2, 0),
gsSPEndDisplayList(),
};

Gfx sen_qitem_yajirushi5_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0),
gsDPSetPrimColor(0, 255, 215, 165, 60, 255),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, sen_qitem_yajirushi),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&sen_qitem_v[8], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 3, 0, 2, 0),
gsSPEndDisplayList(),
};

Gfx sen_qitem_wakuT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0),
gsDPSetPrimColor(0, 255, 255, 245, 140, 255),
gsDPSetEnvColor(215, 165, 60, 255),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 64, 32, sen_qitem_waku_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&sen_qitem_v[12], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};

Gfx sen_qitem_yajirushiT_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0),
gsDPSetTextureImage_Dolphin(G_IM_FMT_I, G_IM_SIZ_4b, 16, 16, sen_item2_yaji_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 15, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&sen_qitem_v[16], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};

Gfx sen_qitem_yajirushi2T_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0),
gsDPSetPrimColor(0, 255, 215, 165, 60, 255),
gsDPSetEnvColor(30, 20, 20, 255),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, sen_win_yaji2_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&sen_qitem_v[20], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};

Gfx sen_qitem_yajirushi4T_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0),
gsDPSetPrimColor(0, 255, 215, 165, 60, 255),
gsDPSetEnvColor(30, 20, 20, 255),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, sen_itemw_yaji2_tex),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&sen_qitem_v[24], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};

Gfx sen_qitem_yajirushi6T_model[] ATTRIBUTE_ALIGN(8) = {
gsDPPipeSync(),
gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0),
gsDPSetPrimColor(0, 255, 215, 165, 60, 255),
gsDPSetEnvColor(30, 20, 20, 255),
gsDPSetTextureImage_Dolphin(G_IM_FMT_IA, G_IM_SIZ_8b, 16, 16, sen_qitem_yajirushi2),
gsDPSetTile_Dolphin(G_DOLPHIN_TLUT_DEFAULT_MODE, 0, 0, GX_MIRROR, GX_MIRROR, 0, 0),
gsSPVertex(&sen_qitem_v[28], 4, 0),
gsSP2Triangles(0, 1, 2, 0, 1, 3, 2, 0),
gsSPEndDisplayList(),
};

/* EPLUS_RUNTIME_FILE_BEGIN */
#ifdef TARGET_PC

extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);
void _pc_load_src_data_always_sen_qitem_yajirushi2_c(void) {
    pc_load_asset("assets/forestd/sen_qitem_yajirushi2/sen_qitem_kage_tex.bin", sen_qitem_kage_tex, 0x400, 0x4B9660, 2, 0);
    pc_load_asset("assets/forestd/sen_qitem_yajirushi2/sen_win_yaji2_tex.bin", sen_win_yaji2_tex, 0x100, 0x4B9A60, 2, 0);
    pc_load_asset("assets/forestd/sen_qitem_yajirushi2/sen_qitem_waku_tex.bin", sen_qitem_waku_tex, 0x800, 0x4B9B60, 2, 0);
    pc_load_asset("assets/forestd/sen_qitem_yajirushi2/sen_itemw_yaji2_tex.bin", sen_itemw_yaji2_tex, 0x100, 0x4BA360, 2, 0);
    pc_load_asset("assets/forestd/sen_qitem_yajirushi2/sen_itemw_yaji_tex.bin", sen_itemw_yaji_tex, 0x80, 0x4BA5E0, 2, 0);
    pc_load_asset("assets/forestd/sen_qitem_yajirushi2/sen_item2_yaji_tex.bin", sen_item2_yaji_tex, 0x80, 0x4BA660, 2, 0);
}
#endif
/* EPLUS_RUNTIME_FILE_END */
