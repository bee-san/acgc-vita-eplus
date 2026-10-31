#include "m_sdcard.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern "C" {
int mCsd_probe_chk(void);
int mSdcardprobe_fg_chk(void);
int mSD_sdcard_mura_write(void*, u32, int);
int mSD_sdcard_mura_read(void*, u32);
int mSD_sdcard_tiff_read(void*, size_t, s32);
int mSD_sdcard_format(void);
int mSD_sdcard_write_protect_check(void);
int mSD_mura_allcount_get(s32*);
int mSD_mura_nextname_get(u8*, int*);
int mCD_SaveTiff_sdcard_bg(void);
bool mSD_TiffToRGB565(void*, void*);
}

int main(void) {
    u8 input[64], output[64], name[8];
    s32 count = -1;
    int next = 123, picture_count = -1;
    memset(input, 0xC3, sizeof(input));
    memset(output, 0x69, sizeof(output));
    memset(name, 0x42, sizeof(name));
    mSD_static_clear();
    assert(mCsd_sdcard_slot_chk() == -1);
    assert(mCsd_sdcard_sweet_chk() == 0);
    assert(mCsd_sdcard_selectslot_sweet_chk(0) == 0);
    assert(mCsd_sdcard_selectslot_sweet_chk(1) == 0);
    mCsd_exitence_chk_start();
    assert(mCsd_exitence_chk() == 0);
    assert(mCsd_probe_chk() == 0x22);
    mCsd_mura_read_start();
    assert(mCsd_thread_result_chk() == 1); /* completed, not successful I/O */
    assert(mSdcardprobe_fg_chk() == 0x22);
    assert(mSD_sdcard_mura_write(input, sizeof(input), 1) == 0x22);
    assert(mSD_sdcard_mura_read(output, sizeof(output)) == 0x22);
    assert(mSD_sdcard_tiff_read(output, sizeof(output), 0) == 0x22);
    assert(mSD_sdcard_format() == 0x22);
    assert(mCsd_sd_format_wait() == 0x22);
    assert(mSD_sdcard_write_protect_check() == 0x22);
    assert(mCD_SaveTiff_sdcard_bg() == 0x22);
    assert(!mSD_TiffToRGB565(input, output));
    assert(mSD_mura_allcount_get(&count) == 0x22 && count == 0);
    assert(mSD_mura_nextname_get(name, &next) == 0x22 && next == 0);
    for (unsigned i = 0; i < sizeof(output); ++i) assert(output[i] == 0x69);
    for (unsigned i = 0; i < sizeof(input); ++i) assert(input[i] == 0xC3);
    for (unsigned i = 0; i < sizeof(name); ++i) assert(name[i] == 0x42);
    assert(mSD_tiff_nextnumber_get(&next, &picture_count) == 0x22 && next == -1 && picture_count == 0);
    assert(mSD_tiff_remove_all() == 0x22);
    assert(mSD_mura_remove_all() == 0x22);
    assert(mSD_mura_make_directory() == 0x22);
    assert(mSD_mura_specification_remove(name) == 0x22);
    puts("e+ SD adapter reports disconnected hardware without modifying import buffers");
    return 0;
}
