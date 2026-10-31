/* Include the production reader to exercise its private Yaz0 decoder too. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/pc_disc.c"

int g_pc_verbose = 0;
_Static_assert(sizeof(u32) == 4, "Use the game's 32-bit ABI for this test");

static void test_yaz0(void) {
    u8 literal[] = {'Y', 'a', 'z', '0', 0, 0, 0, 4,
                    0, 0, 0, 0, 0, 0, 0, 0, 0xF0, 't', 'e', 's', 't'};
    u8 backreference[] = {'Y', 'a', 'z', '0', 0, 0, 0, 4,
                          0, 0, 0, 0, 0, 0, 0, 0, 0, 0x10, 0};
    u8 oversized[] = {'Y', 'a', 'z', '0', 0xFF, 0xFF, 0xFF, 0xFF,
                      0, 0, 0, 0, 0, 0, 0, 0};
    u32 bytes = 0;
    u8 *result = yaz0_decode(literal, sizeof(literal), &bytes);
    assert(result && bytes == 4 && memcmp(result, "test", 4) == 0);
    free(result);
    assert(yaz0_decode(literal, sizeof(literal) - 1, &bytes) == NULL);
    assert(yaz0_decode(backreference, sizeof(backreference), &bytes) == NULL);
    assert(yaz0_decode(oversized, sizeof(oversized), &bytes) == NULL);
    puts("native Yaz0 literal, truncation, distance and allocation bounds passed");
}

int main(int argc, char **argv) {
    static const char *modules[] = {"foresta", "forestd", "foresti", "foresto"};
    unsigned int bytes, i;
    u8 *data;
    char path[1024], resource[64];
    FILE *file;
    test_yaz0();
    if (argc == 2 && strcmp(argv[1], "--reject") == 0) {
        assert(pc_disc_init() == 0);
        assert(pc_disc_is_open() == 0);
        puts("unsupported USA disc rejected");
        return 0;
    }
    if (argc != 3 || strcmp(argv[1], "--extract") != 0) return 2;
    assert(pc_disc_init() == 1 && pc_disc_is_open() == 1);
    bytes = 42;
    assert(pc_disc_extract_named("missing.rel.szs", &bytes) == NULL && bytes == 0);
    data = pc_disc_extract_dol_sized(&bytes);
    assert(data && bytes > 0);
    snprintf(path, sizeof(path), "%s/main.dol", argv[2]);
    file = fopen(path, "wx"); assert(file);
    assert(fwrite(data, 1, bytes, file) == bytes && fclose(file) == 0);
    printf("main.dol %u\n", bytes);
    free(data);
    for (i = 0; i < sizeof(modules) / sizeof(modules[0]); i++) {
        snprintf(resource, sizeof(resource), "%s.rel.szs", modules[i]);
        data = pc_disc_extract_named(resource, &bytes);
        assert(data && bytes > 0 && memcmp(data, "Yaz0", 4) != 0);
        snprintf(path, sizeof(path), "%s/%s.rel", argv[2], modules[i]);
        file = fopen(path, "wx"); assert(file);
        assert(fwrite(data, 1, bytes, file) == bytes && fclose(file) == 0);
        printf("%s.rel %u\n", modules[i], bytes);
        free(data);
    }
    pc_disc_shutdown();
    assert(pc_disc_is_open() == 0);
    return 0;
}
