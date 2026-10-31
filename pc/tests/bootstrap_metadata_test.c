#include <stdio.h>
#include <stdint.h>
#include "eplus_original_addresses.h"
#include "../../src/static/initial_menu.c"
#include "../../src/static/bootdata/logo_nin.c"

u8 logo_nin1_tex[0x1000];
u8 logo_nin2_tex[0x1000];
Vtx logo_nin_v[8];

static u32 original_pointer(u32 value) {
#define MAP(name) if (value == (u32)(uintptr_t)&name) return EPLUS_ORIG_##name
    MAP(viewport); MAP(projection); MAP(lookat); MAP(default_model_scale);
    MAP(logo_model_scale); MAP(logo_nin1_tex); MAP(logo_nin2_tex); MAP(logo_nin_v);
    return value;
#undef MAP
}

static void words(const char* name, const void* data, size_t size, int gfx) {
    const u32* values = data;
    printf("%s", name);
    for (size_t i = 0; i < size / 4; i++)
        printf(" %08x", gfx && (i & 1) ? original_pointer(values[i]) : values[i]);
    putchar('\n');
}

int main(void) {
    words("projection", &projection, sizeof(projection), 0);
    words("lookat", &lookat, sizeof(lookat), 0);
    words("default_model_scale", &default_model_scale, sizeof(default_model_scale), 0);
    words("logo_model_scale", &logo_model_scale, sizeof(logo_model_scale), 0);
    words("initial_dl", initial_dl, sizeof(initial_dl), 1);
    words("gam_win1_moji_setup", gam_win1_moji_setup, sizeof(gam_win1_moji_setup), 1);
    words("logo_ninT_model", logo_ninT_model, sizeof(logo_ninT_model), 1);
    return 0;
}
