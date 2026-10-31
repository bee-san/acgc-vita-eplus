/* Exercise the actual jsyswrap resource functions without a graphics device. */
#include <cassert>
#include <cstdarg>
#include <cstring>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include "eplus_resources.h"

typedef uint32_t u32;
typedef uint8_t u8;
enum { FALSE = 0, EXPAND_SWITCH_DEFAULT = 0 };
struct CSDIFileEntry { u32 mSize; };
struct MockArchive { unsigned int id; };
struct Fatal {};
static void* forest_arc_aram_p;
static void* forest_arc_aram2_p;
static void* forest_arc_aram_msg_p;
static void* forest_arc_aram_script_p;
static u32 jw_audio_aram_size = 0x81B040;
static u32 gameheap_len;
static void* gameheap_base;
static int missing_archive = -1, missing_resource = -1, bad_size_resource = -1;
static unsigned int mounts[EPLUS_ARC_COUNT];
static unsigned int heap_inits;
enum { RESOURCE_NUM = 80 };
enum { BOOT_IorO_TYPE_DEFAULT, BOOT_IorO_TYPE_OUTSIDE, BOOT_IorO_TYPE_INSIDE,
       BOOT_IorO_TYPE_PLAYERSELECT, BOOT_IorO_TYPE_NUM };
static bool bound_scene_data;
static int pc_assets_ready() { return bound_scene_data; }

static void OSReport(const char*, ...) {}
[[noreturn]] static void test_abort() { throw Fatal(); }
#define abort test_abort
static void* JC_JKRAramArchive_new() { return new MockArchive; }
static int JC__JKRMountFixedAramArchive(void* pointer, const char* name) {
    for (unsigned int i = 0; i < EPLUS_ARC_COUNT; i++) {
        if (std::strcmp(name, eplus_archive_names[i]) == 0) {
            static_cast<MockArchive*>(pointer)->id = i;
            mounts[i]++;
            return (int)i != missing_archive;
        }
    }
    return FALSE;
}
static CSDIFileEntry* JC__JKRGetResourceEntry_byName(u32 type, const char* name, void* pointer) {
    assert(type == 0x44415441);  // DATA
    static CSDIFileEntry entry;
    for (unsigned int i = 0; i < EPLUS_RESOURCE_COUNT; i++) {
        if (eplus_resources[i].archive == static_cast<MockArchive*>(pointer)->id &&
            std::strcmp(name, eplus_resources[i].name) == 0) {
            if ((int)i == missing_resource) return nullptr;
            entry.mSize = eplus_resources[i].size + ((int)i == bad_size_resource ? 1 : 0);
            return &entry;
        }
    }
    return nullptr;
}
static u32 JC_JKRAramArchive_getAramAddress_byName(void* pointer, u32, const char*) {
    return 0x100000 + static_cast<MockArchive*>(pointer)->id * 0x100000;
}
static u8* JKRAramToMainRam(u32, u8* dst, u32, int, int, void*, int, void*) { return dst; }
static void* JC_JFWSystem_getSystemHeap() { return nullptr; }
static void JC_JKRExpHeap_changeGroupID(void*, int) {}
static void ReportDiskID() {}
static u32 JC_JKRHeap_getFreeSize(void*) { return 0x20000; }
static void* JC_JKRHeap_alloc(void*, u32 size, int) { return std::malloc(size); }
static void MallocInit(void*, u32 size) { assert(size == 0x10000); heap_inits++; }

#include "jsyswrap_resource_functions.inc"
#include "jsyswrap_mount_functions.inc"
#include "boot_scene_selection.inc"

template<class F> static void expect_fatal(F function) {
    bool failed = false;
    try { function(); } catch (Fatal&) { failed = true; }
    assert(failed);
}

int main() {
    expect_fatal([] { JW_GetAramAddress(68); });  // message archive is not mounted
    expect_fatal([] { JW_GetResSizeFileNo(-1); });
    expect_fatal([] { JW_GetAramAddress(RESOURCE_NUM); });
    expect_fatal([] { ReloadLink_module_IorO(BOOT_IorO_TYPE_OUTSIDE); });
    bound_scene_data = true;
    for (int type = 0; type < BOOT_IorO_TYPE_NUM; type++) ReloadLink_module_IorO(type);
    expect_fatal([] { ReloadLink_module_IorO(-1); });
    expect_fatal([] { ReloadLink_module_IorO(BOOT_IorO_TYPE_NUM); });
    missing_archive = EPLUS_ARC_MESSAGE;
    expect_fatal([] { JW_Init4(); });
    delete static_cast<MockArchive*>(forest_arc_aram_msg_p);
    forest_arc_aram_msg_p = nullptr;
    missing_archive = -1;

    JW_Init2();
    assert(heap_inits == 1 && mounts[EPLUS_ARC_FIRST] == 1 && mounts[EPLUS_ARC_SCRIPT] == 1);
    JW_Init3();
    JW_Init4();
    for (unsigned int i = 0; i < EPLUS_RESOURCE_COUNT; i++) {
        assert(JW_GetResSizeFileNo(i) == eplus_resources[i].size);
        assert(JW_GetAramAddress(i) == 0x100000 + eplus_resources[i].archive * 0x100000);
    }
    JW_Init3();
    assert(mounts[EPLUS_ARC_SECOND] == 1);  // repeated mount is harmless
    bad_size_resource = 68;
    expect_fatal([] { JW_GetResSizeFileNo(68); });
    bad_size_resource = -1;
    missing_resource = 70;
    expect_fatal([] { JW_GetAramAddress(70); });
    missing_resource = -1;
    jw_audio_aram_size = 0;
    expect_fatal([] { JW_GetAudioAramSize(); });

    std::free(gameheap_base);
    delete static_cast<MockArchive*>(forest_arc_aram_p);
    delete static_cast<MockArchive*>(forest_arc_aram2_p);
    delete static_cast<MockArchive*>(forest_arc_aram_msg_p);
    delete static_cast<MockArchive*>(forest_arc_aram_script_p);
    std::puts("All 80 e+ resource routes and required-resource failure paths passed.");
}
