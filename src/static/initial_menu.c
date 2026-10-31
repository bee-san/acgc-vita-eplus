#include "initial_menu.h"
#include "bootdata.h"
#include "jsyswrap.h"
#include "libforest/gbi_extensions.h"
#include "dolphin/os.h"

/* Native platform bootstrap: the GameCube progressive-scan selection thread
 * does not run on Vita. The game still calls make_dl_nintendo_logo from its
 * genuine e+ trademark actor. These matrices and commands match the e+ DOL,
 * including its 1/100 model scale and two-part Nintendo artwork. */
#define G_CC_LOGO 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0

static Vp viewport = { 1280, 960, 511, 0, 1280, 960, 511, 0 };
static Mtx projection = {
    0, 0, 0, 0, 0, 0xFFFF0000, 0, 0xFFFF0001,
    0x00CC0000, 0, 0x00000111, 0, 0, 0xFFFF0000, 0, 0
};
static Mtx lookat = {
    0x10000, 0, 1, 0, 0, 0x10000, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0
};
static Mtx default_model_scale = {
    0x20000, 0, 2, 0, 0, 0x10000, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0
};
static Mtx logo_model_scale = {
    0, 0, 0, 0, 0, 0x10000, 0, 1,
    0x028F0000, 0, 0x0000028F, 0, 0, 0, 0, 0
};

static Gfx initial_dl[] = {
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 640, 480),
    gsSPClipRatio(FRUSTRATIO_2),
    gsSPViewport(&viewport),
    gsSPMatrix(&projection, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION),
    gsSPMatrix(&lookat, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION),
    gsSPMatrix(&default_model_scale, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_DISABLE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_NOOP | G_RM_NOOP2),
    gsSPEndDisplayList(),
};

static Gfx gam_win1_moji_setup[] = {
    gsSPTexture(0, 0, 0, 0, G_ON),
    gsDPSetCombineMode(G_CC_BLENDPRIMDECALA, G_CC_BLENDPRIMDECALA),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPLoadGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};

void make_dl_nintendo_logo(Gfx** gpp, u32 alpha) {
    Gfx* g = *gpp;
    gSPDisplayList(g++, initial_dl);
    gSPDisplayList(g++, gam_win1_moji_setup);
    gSPMatrix(g++, &logo_model_scale, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetCombineMode(g++, G_CC_LOGO, G_CC_LOGO);
    gDPSetPrimColor(g++, 0, 255, LOGO_COLOR_R, LOGO_COLOR_G, LOGO_COLOR_B, alpha);
    gSPDisplayList(g++, logo_ninT_model);
    gSPPopMatrix(g++, G_MTX_MODELVIEW);
    *gpp = g;
}

void initial_menu_init(void) {
    OSReport("[e+] Native display selected; GameCube progressive-scan menu is not used.\n");
    JW_SetLogoMode(TRUE);
}

void initial_menu_cleanup(void) {
    JW_SetLogoMode(FALSE);
}
