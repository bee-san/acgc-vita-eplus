/* Compile with -ffunction-sections -fdata-sections -Wl,--gc-sections so this
 * exercises the actual loader without linking a complete game executable. */
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "../src/pc_assets.c"

int main(void) {
    assert(!pc_assets_ready());
    unsigned char original[32], guarded[36], before[36];
    unsigned int i, errors;
    for (i = 0; i < sizeof(original); i++) original[i] = (unsigned char)i;
    images[SRC_FORESTD].data = original;
    images[SRC_FORESTD].size = sizeof(original);
    memset(guarded, 0xA5, sizeof(guarded));

    pc_load_asset("jp-font", guarded + 2, 4, 3, SRC_FORESTD, SWAP_NONE);
    assert(guarded[0] == 0xA5 && guarded[1] == 0xA5 && guarded[6] == 0xA5);
    assert(memcmp(guarded + 2, original + 3, 4) == 0);

    pc_load_asset("jp-palette", guarded + 2, 4, 0, SRC_FORESTD, SWAP_U16);
    assert(memcmp(guarded + 2, (unsigned char[]){1, 0, 3, 2}, 4) == 0);
    pc_load_asset("jp-word", guarded + 2, 4, 0, SRC_FORESTD, SWAP_U32);
    assert(memcmp(guarded + 2, (unsigned char[]){3, 2, 1, 0}, 4) == 0);

    pc_load_asset("jp-vertex", guarded + 2, 16, 0, SRC_FORESTD, SWAP_VTX);
    for (i = 0; i < 12; i++) assert(guarded[2 + i] == (i ^ 1));
    assert(memcmp(guarded + 14, original + 12, 4) == 0); /* RGBA stays bytewise. */

    pc_load_asset("jp-field-combos", guarded + 2, 12, 0, SRC_FORESTD, SWAP_FIELD_COMBO);
    assert(memcmp(guarded + 2, (unsigned char[]){1, 0, 3, 2, 4, 5, 7, 6, 9, 8, 10, 11}, 12) == 0);
    assert(guarded[0] == 0xA5 && guarded[1] == 0xA5 && guarded[18] == 0xA5);

    memcpy(before, guarded, sizeof(before));
    errors = pc_assets_error_count();
    pc_load_asset("offset-overflow", guarded + 2, 4, UINT32_MAX, SRC_FORESTD, SWAP_NONE);
    pc_load_asset("end-overflow", guarded + 2, UINT32_MAX, 1, SRC_FORESTD, SWAP_NONE);
    pc_load_asset("short-image", guarded + 2, 4, 30, SRC_FORESTD, SWAP_NONE);
    pc_load_asset("missing-image", guarded + 2, 4, 0, SRC_FORESTI, SWAP_NONE);
    pc_load_asset("unaligned-palette-size", guarded + 2, 3, 0, SRC_FORESTD, SWAP_U16);
    pc_load_asset("invalid-source", guarded + 2, 4, 0, -1, SWAP_NONE);
    pc_load_asset("partial-field-combo", guarded + 2, 7, 0, SRC_FORESTD, SWAP_FIELD_COMBO);
    assert(pc_assets_error_count() == errors + 7);
    assert(memcmp(before, guarded, sizeof(before)) == 0); /* Failure never writes. */

    {
        unsigned short pal[] = {0xFFFF, 0x0000, 0xF801};
        pc_assets_pal_n64_to_gc(pal, 3);
        assert(pal[0] == 0xFFFF && pal[1] == 0x0000 && pal[2] == 0xFC00);
    }
    puts("runtime asset bounds, overflow and endian tests passed");
    return 0;
}
