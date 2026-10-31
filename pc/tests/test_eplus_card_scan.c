/* The card scanner must reject USA/JP+ towns, e+ auxiliary files and
 * truncated files before selecting an e+ town. No original game data. */
#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern void CARDInit(void);
extern int pc_card_scan_for_gci(long chan, char* path, int size);

static void fixture(const char* path, const char game[6], const char* name,
                    unsigned sectors, int full_body) {
    unsigned char header[64] = {0};
    FILE* fp;
    memcpy(header, game, 6);
    memcpy(header + 8, name, strlen(name));
    header[0x38] = sectors >> 8;
    header[0x39] = sectors;
    fp = fopen(path, "wb");
    assert(fp);
    assert(fwrite(header, 1, sizeof(header), fp) == sizeof(header));
    if (full_body) {
        assert(fseek(fp, 64 + sectors * 0x2000 - 1, SEEK_SET) == 0);
        assert(fputc(0, fp) != EOF);
    }
    assert(fclose(fp) == 0);
}

int main(void) {
    char temp[] = ".runtime/eplus-card-scan-XXXXXX";
    char found[512];
    int cwd = open(".", O_RDONLY);
    assert(cwd >= 0 && mkdtemp(temp));
    assert(chdir(temp) == 0);
    CARDInit();
    assert(!pc_card_scan_for_gci(0, found, sizeof(found)));
    fixture("save/card_a/usa.gci", "GAFE01", "DobutsunomoriP_MURA", 57, 1);
    fixture("save/card_a/jp-plus.gci", "GAFJ01", "DobutsunomoriP_MURA", 57, 1);
    fixture("save/card_a/design.gci", "GAEJ01", "DobutsunomoriE_MD0", 8, 1);
    fixture("save/card_a/truncated.gci", "GAEJ01", "DobutsunomoriE_MURA", 57, 0);
    assert(!pc_card_scan_for_gci(0, found, sizeof(found)));
    fixture("save/card_a/town.gci", "GAEJ01", "DobutsunomoriE_MURA", 57, 1);
    assert(pc_card_scan_for_gci(0, found, sizeof(found)));
    assert(strcmp(found, "save/card_a/town.gci") == 0);
    unlink("save/card_a/usa.gci");
    unlink("save/card_a/jp-plus.gci");
    unlink("save/card_a/design.gci");
    unlink("save/card_a/truncated.gci");
    unlink("save/card_a/town.gci");
    rmdir("save/card_a"); rmdir("save/card_b"); rmdir("save");
    assert(fchdir(cwd) == 0);
    close(cwd);
    assert(rmdir(temp) == 0);
    puts("e+ card scanner rejects wrong regions, auxiliary GCIs and truncated towns");
    return 0;
}
