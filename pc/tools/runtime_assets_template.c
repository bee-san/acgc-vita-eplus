/* Generated GAEJ01_01 asset locations. No original game bytes are embedded. */
#if defined(TARGET_PC) || defined(TARGET_VITA)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "PR/gbi.h"
#include "pc_assets.h"
#include "pc_disc.h"

enum { SRC_FORESTA, SRC_DOL, SRC_FORESTD, SRC_FORESTI, SRC_FORESTO, SRC_COUNT };
enum { SWAP_NONE, SWAP_U16, SWAP_VTX, SWAP_U32, SWAP_FIELD_COMBO };
typedef struct { u8 *data; unsigned int size; } AssetImage;
static AssetImage images[SRC_COUNT];
static unsigned int load_errors;
static int assets_initialized;

void pc_bswap_asset_u16(void *data, unsigned int size) {
    u8 *p = (u8 *)data;
    unsigned int i;
    for (i = 0; i + 1 < size; i += 2) { u8 a = p[i]; p[i] = p[i + 1]; p[i + 1] = a; }
}

void pc_bswap_asset_u32(void *data, unsigned int size) {
    u8 *p = (u8 *)data;
    unsigned int i;
    for (i = 0; i + 3 < size; i += 4) {
        u8 a = p[i], b = p[i + 1];
        p[i] = p[i + 3]; p[i + 1] = p[i + 2]; p[i + 2] = b; p[i + 3] = a;
    }
}

void pc_bswap_asset_vtx(void *data, unsigned int size) {
    u8 *p = (u8 *)data;
    unsigned int i;
    for (i = 0; i + 15 < size; i += 16) pc_bswap_asset_u16(p + i, 12);
}

void pc_assets_pal_n64_to_gc(unsigned short *pal, int count) {
    int i;
    for (i = 0; i < count; i++) {
        u16 v = pal[i];
        pal[i] = (v & 1) ? (u16)(0x8000 | (v >> 1))
                         : (u16)(((v >> 4) & 0xFF00) | ((v >> 3) & 0xF0) | ((v >> 2) & 0x0F));
    }
}

void pc_load_asset(const char *path, void *dest, unsigned int size,
                   unsigned int offset, int source, int swap) {
    AssetImage *image;
    if (!dest || source < 0 || source >= SRC_COUNT || swap < 0 || swap > SWAP_FIELD_COMBO) {
        load_errors++;
        fprintf(stderr, "[e+] Invalid asset descriptor: %s\n", path ? path : "(null)");
        return;
    }
    image = &images[source];
    if (!image->data || offset > image->size || size > image->size - offset ||
        (swap == SWAP_U16 && size % 2) || (swap == SWAP_U32 && size % 4) ||
        (swap == SWAP_VTX && size % 16) || (swap == SWAP_FIELD_COMBO && size % 6)) {
        load_errors++;
        fprintf(stderr, "[e+] Asset outside verified image: %s source=%d offset=%u size=%u image=%u\n",
                path ? path : "(null)", source, offset, size, image->size);
        return;
    }
    memcpy(dest, image->data + offset, size);
    if (swap == SWAP_U16) pc_bswap_asset_u16(dest, size);
    else if (swap == SWAP_U32) pc_bswap_asset_u32(dest, size);
    else if (swap == SWAP_VTX) pc_bswap_asset_vtx(dest, size);
    else if (swap == SWAP_FIELD_COMBO) {
        unsigned int i;
        for (i = 0; i < size; i += 6) pc_bswap_asset_u16((u8 *)dest + i, 4);
    }
}

@DECLARATIONS@

#include "pc_eplus_scene_data.c_inc"

typedef struct {
    const char *path;
    void *dest;
    unsigned int size, offset;
    int source, swap;
} RuntimeAsset;
static const RuntimeAsset runtime_assets[] = {
@ASSET_TABLE@
};

@HOOK_DECLARATIONS@

static u8 *read_original(const char *path, unsigned int *size) {
    FILE *stream = fopen(path, "rb");
    long length;
    u8 *data;
    *size = 0;
    if (!stream) return NULL;
    if (fseek(stream, 0, SEEK_END) || (length = ftell(stream)) < 0 ||
        (unsigned long)length > 128ul * 1024ul * 1024ul || fseek(stream, 0, SEEK_SET)) {
        fclose(stream); return NULL;
    }
    data = (u8 *)malloc((size_t)length);
    if (!data || fread(data, 1, (size_t)length, stream) != (size_t)length) {
        free(data); fclose(stream); return NULL;
    }
    fclose(stream);
    *size = (unsigned int)length;
    return data;
}

unsigned int pc_assets_error_count(void) { return load_errors; }
int pc_assets_ready(void) { return assets_initialized && load_errors == 0; }

void pc_assets_init(void) {
    static const char *names[SRC_COUNT] = {
        "foresta.rel.szs", NULL, "forestd.rel.szs", "foresti.rel.szs", "foresto.rel.szs"
    };
    unsigned int i;
    assets_initialized = 0;
    load_errors = 0;
    for (i = 0; i < SRC_COUNT; i++) {
        images[i].data = NULL;
        images[i].size = 0;
        if (pc_disc_is_open()) {
            images[i].data = (i == SRC_DOL)
                ? pc_disc_extract_dol_sized(&images[i].size)
                : pc_disc_extract_named(names[i], &images[i].size);
        } else {
            char path[128];
            if (i == SRC_DOL) snprintf(path, sizeof(path), "orig/GAEJ01_01/sys/main.dol");
            else snprintf(path, sizeof(path), "orig/GAEJ01_01/files/%s.rel",
                          i == SRC_FORESTA ? "foresta" : i == SRC_FORESTD ? "forestd" :
                          i == SRC_FORESTI ? "foresti" : "foresto");
            images[i].data = read_original(path, &images[i].size);
        }
        if (!images[i].data) {
            fprintf(stderr, "[e+] Cannot load original image %u\n", i);
            load_errors++;
        }
    }
    if (!load_errors) {
        for (i = 0; i < sizeof(runtime_assets) / sizeof(runtime_assets[0]); i++) {
            const RuntimeAsset *a = &runtime_assets[i];
            pc_load_asset(a->path, a->dest, a->size, a->offset, a->source, a->swap);
        }
@HOOK_CALLS@
        pc_scene_data_load();
    }
    /* Function-local arrays are lifted and initialized eagerly, so all
       original image allocations can be released before starting the game. */
    for (i = 0; i < SRC_COUNT; i++) {
        free(images[i].data);
        images[i].data = NULL;
        images[i].size = 0;
    }
    assets_initialized = load_errors == 0;
    fprintf(stderr, "[e+] Runtime asset initialization: %u errors\n", load_errors);
}
#endif
