/* Exercise the actual game loader against user-supplied disc resources on LE. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef struct { u8 r, g, b, a; } rgba_t;
typedef struct { u32 address; int index; u8* buf; u32 buf_size, load_size; } mMsg_bmg_info_c;
typedef struct { u32 magic, size; u16 entry_cnt, entry_size; u32 pad; } mMsg_bmg_info_section_c;
typedef struct { u32 magic, size; } mMsg_bmg_data_section_c;
typedef struct { u32 start_addr; int entry_idx; rgba_t color; } mMsg_bmc_info_c;

#define TRUE 1
#define FALSE 0
#define ATTRIBUTE_ALIGN(n) __attribute__((aligned(n)))
#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define ALIGN_PREV(v, a) ((v) & ~((a) - 1))
#define ALIGN_NEXT(v, a) (((v) + (a) - 1) & ~((a) - 1))
#define bcopy(src, dst, n) memmove(dst, src, n)
#define mem_clear(dst, n, c) memset(dst, c, n)
#define rgba_t_move(dst, src) (*(dst) = *(src))

static u8* msg_data;
static u8* color_data;
static size_t msg_size, color_size;
static const u32 color_address = 0x10000000;
static void _JW_GetResourceAram(u32 address, u8* dst, u32 size) {
    const u8* source = msg_data;
    size_t source_size = msg_size;
    if (address >= color_address) {
        address -= color_address;
        source = color_data;
        source_size = color_size;
    }
    assert((address & 31) == 0 && (size & 31) == 0);
    assert(size <= 0x740);
    assert(address <= source_size && size <= source_size - address);
    memcpy(dst, source + address, size);
}

#include "../../src/game/m_msg_bmg.c_inc"

static u8* read_file(const char* path, size_t* file_size, size_t* padded_size) {
    FILE* stream = fopen(path, "rb");
    assert(stream != NULL);
    assert(fseek(stream, 0, SEEK_END) == 0);
    long length = ftell(stream);
    assert(length >= 0);
    rewind(stream);
    *file_size = (size_t)length;
    *padded_size = ALIGN_NEXT(*file_size, 32);
    u8* data = calloc(*padded_size, 1);
    assert(data != NULL);
    assert(fread(data, 1, *file_size, stream) == *file_size);
    assert(fclose(stream) == 0);
    return data;
}

static u32 read_be32(const u8* p) {
    return (u32)p[0] * 0x1000000u + (u32)p[1] * 0x10000u + (u32)p[2] * 0x100u + p[3];
}

int main(int argc, char** argv) {
    assert(argc == 3);
    assert(*(const u8*)&(const u32){1} == 1); /* This regression test is for LE. */
    size_t msg_file_size, color_file_size;
    msg_data = read_file(argv[1], &msg_file_size, &msg_size);
    color_data = read_file(argv[2], &color_file_size, &color_size);
    const u32 inf_size = read_be32(msg_data + 36);
    const unsigned count = (unsigned)msg_data[40] * 256u + msg_data[41];
    const unsigned stride = (unsigned)msg_data[42] * 256u + msg_data[43];
    /* Locate the actual section marker independently of the loader's entry
     * arithmetic, then check both original INF1-size conventions. */
    u32 dat = 0;
    for (u32 offset = 32; offset + 8 <= msg_file_size; offset += 32) {
        if (memcmp(msg_data + offset, "DAT1", 4) == 0) { dat = offset; break; }
    }
    assert(dat != 0 && (inf_size == dat || inf_size + 32 == dat));
    const u32 payload_size = read_be32(msg_data + dat + 4);
    assert(dat + 8 + payload_size == msg_file_size);
    u8 output[0x740];
    mMsg_bmg_info_c info;
    for (unsigned index = 0; index < count; index++) {
        u32 start = read_be32(msg_data + 48 + index * stride);
        u32 end = index + 1 == count ? payload_size : read_be32(msg_data + 48 + (index + 1) * stride);
        u32 expected = end - start;
        if (expected > sizeof(output)) expected = sizeof(output);
        memset(output, 0xa5, sizeof(output));
        mMsgLoad_bmg_init(&info, 0, (int)index, output, sizeof(output));
        assert(mMsgLoad_bmg_load(&info) == TRUE);
        assert(info.load_size == expected);
        assert(memcmp(output, msg_data + dat + 8 + start, expected) == 0);
    }
    mMsgLoad_bmg_init(&info, 0, -1, output, sizeof(output));
    assert(mMsgLoad_bmg_load(&info) == FALSE && info.load_size == 0);
    info.index = (int)count;
    assert(mMsgLoad_bmg_load(&info) == FALSE && info.load_size == 0);
    info.index = 0;
    msg_data[32] ^= 1;
    assert(mMsgLoad_bmg_load(&info) == FALSE);
    msg_data[32] ^= 1;
    msg_data[dat] ^= 1;
    assert(mMsgLoad_bmg_load(&info) == FALSE);
    msg_data[dat] ^= 1;

    /* Largest unaligned read used to overrun the 0x740-byte scratch buffer. */
    mMsgLoad_get_res(0, 0x123, sizeof(output), output);
    assert(memcmp(output, msg_data + 0x123, sizeof(output)) == 0);

    mMsgLoad_bmc_ct();
    unsigned colors = (unsigned)color_data[40] * 256u + color_data[41];
    assert(44 + 4 * colors <= color_file_size);
    for (unsigned index = 0; index < colors; index++) {
        mMsg_bmc_info_c color;
        mMsgLoad_bmc_init(&color, color_address, (int)index);
        mMsgLoad_bmc_load(&color);
        assert(memcmp(&color.color, color_data + 44 + 4 * index, 4) == 0);
    }

    /* Non-four-byte INF strides must not read metadata as the next offset. */
    u8 fixture[96] = {0};
    fixture[32] = 'I'; fixture[33] = 'N'; fixture[34] = 'F'; fixture[35] = '1';
    fixture[39] = 32; fixture[41] = 2; fixture[43] = 8;
    fixture[55] = 99; fixture[59] = 2;
    fixture[64] = 'D'; fixture[65] = 'A'; fixture[66] = 'T'; fixture[67] = '1';
    fixture[71] = 4;
    memcpy(fixture + 72, "ABCD", 4);
    free(msg_data);
    msg_data = fixture;
    msg_size = sizeof(fixture);
    mMsgLoad_bmg_init(&info, 0, 0, output, sizeof(output));
    assert(mMsgLoad_bmg_load(&info) == TRUE && info.load_size == 2);
    assert(memcmp(output, "AB", 2) == 0);
    info.index = 1;
    assert(mMsgLoad_bmg_load(&info) == TRUE && info.load_size == 2);
    assert(memcmp(output, "CD", 2) == 0);
    fixture[59] = 255;
    assert(mMsgLoad_bmg_load(&info) == FALSE);
    fixture[59] = 2;
    fixture[39] = 64;  /* string.bin's header-inclusive convention */
    assert(mMsgLoad_bmg_load(&info) == TRUE && info.load_size == 2);
    assert(memcmp(output, "CD", 2) == 0);
    fixture[39] = 48;  /* neither original convention */
    assert(mMsgLoad_bmg_load(&info) == FALSE && info.load_size == 0);
    free(color_data);
    printf("Verified %u actual-disc messages, %u colors, bounds and unaligned scratch reads.\n", count, colors);
    return 0;
}
