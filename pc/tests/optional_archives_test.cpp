#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdint.h>
#include "types.h"
extern "C" {
#include "pc_disc.h"
int g_pc_verbose = 0;
}

struct Fatal {};
static void OSReport(const char*, ...) {}
[[noreturn]] static void JW_ResourceError(const char*) { throw Fatal(); }
#include "../../src/static/jsyswrap_eplus_archives.c_inc"

template<class F> static void expect_fatal(F function) {
    bool failed = false;
    try { function(); } catch (Fatal&) { failed = true; }
    assert(failed);
}

static void put32(u8* data, u32 value) {
    data[0] = value >> 24; data[1] = value >> 16; data[2] = value >> 8; data[3] = value;
}

int main(int argc, char** argv) {
    assert(argc == 2 && pc_disc_init());
    for (unsigned int index = 0; index < EPLUS_OPTIONAL_MEMBER_COUNT; index++) {
        u8* member = jw_optional_member(index);
        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", argv[1], eplus_optional_members[index].name);
        FILE* file = fopen(path, "wx"); assert(file);
        assert(fwrite(member, 1, eplus_optional_members[index].size, file) == eplus_optional_members[index].size);
        assert(fclose(file) == 0);
    }
    assert((uintptr_t)JW_Get_AgbTargetNpcBody_InAgbArchiveFile0_data_p() == (uintptr_t)jw_optional_member(0));
    assert((uintptr_t)JW_Get_AgbTargetNpcHead_InAgbArchiveFile0_data_p() == (uintptr_t)jw_optional_member(1));
    assert((uintptr_t)JW_Get_AgbTargetNpcPal_InAgbArchiveFile0_data_p() == (uintptr_t)jw_optional_member(2));
    assert((uintptr_t)JW_Get_AgbTargetPlayerBody_InAgbArchiveFile0_data_p() == (uintptr_t)jw_optional_member(3));
    assert((uintptr_t)JW_Get_AgbTargetPlayerHead_InAgbArchiveFile0_data_p() == (uintptr_t)jw_optional_member(4));
    assert((uintptr_t)JW_Get_AgbTargetPlayerPal_InAgbArchiveFile0_data_p() == (uintptr_t)jw_optional_member(5));
    for (int game = 0; game < 3; game++) {
        JW_Set_request_type_AgbProg(game);
        assert(JW_Get_request_type_AgbProg() == game && JW_Get_loaded_type_AgbProg() == game);
        assert(JW_Get_AgbTargetClient_InAgbArchiveFile1234_data_p() == jw_optional_member(6 + 2 * game));
        assert(JW_Get_AgbTargetChild_InAgbArchiveFile1234_data_p() == jw_optional_member(7 + 2 * game));
        assert(JW_Get_AgbTargetClient_InAgbArchiveFile1234_size() == eplus_optional_members[6 + 2 * game].size);
        assert(JW_Get_AgbTargetChild_InAgbArchiveFile1234_size() == eplus_optional_members[7 + 2 * game].size);
    }
    assert(JW_Get_AgbTarget_EditorLoader_data_p() == jw_optional_member(12));
    assert(JW_Get_AgbTarget_EditorLoader_size() == eplus_optional_members[12].size);
    assert(JW_Get_AgbTarget_EditorProg_data_p() == jw_optional_member(13));
    assert(JW_Get_AgbTarget_EditorProg_size() == eplus_optional_members[13].size);
    assert(JW_Get_picture_copy_data_p() == jw_optional_member(14));
    assert(JW_Get_SDCardBuffer_p() == nullptr);
    expect_fatal([] { JW_Set_request_type_AgbProg(3); });
    expect_fatal([] { jw_optional_member(EPLUS_OPTIONAL_MEMBER_COUNT); });

    u8* data = jw_optional_data[0];
    u8* original = static_cast<u8*>(malloc(jw_optional_size[0]));
    memcpy(original, data, jw_optional_size[0]);
    const u32 base = jw_optional_u32(data + 8);
    const u32 entries = base + jw_optional_u32(data + base + 12);
    u32 first_file = entries;
    while (jw_optional_u16(data + first_file + 4) & 0x0200) first_file += 20;
    // Run actual production parsing code against corrupted real RARC metadata.
    put32(data + 8, 0xFFFFFFFF); expect_fatal([] { jw_optional_member(0); });
    memcpy(data, original, jw_optional_size[0]);
    put32(data + base + 12, 0xFFFFFFFF); expect_fatal([] { jw_optional_member(0); });
    memcpy(data, original, jw_optional_size[0]);
    put32(data + base + 16, 0); expect_fatal([] { jw_optional_member(0); });
    memcpy(data, original, jw_optional_size[0]);
    put32(data + first_file + 8, 0xFFFFFFFF); expect_fatal([] { jw_optional_member(0); });
    memcpy(data, original, jw_optional_size[0]);
    put32(data + first_file + 12, 1); expect_fatal([] { jw_optional_member(0); });
    memcpy(data, original, jw_optional_size[0]);
    data[first_file + 6] = 0xFF; data[first_file + 7] = 0xFF;
    expect_fatal([] { jw_optional_member(0); });
    memcpy(data, original, jw_optional_size[0]);
    memcpy(data + first_file + 20, data + first_file, 20);
    expect_fatal([] { jw_optional_member(0); });
    memcpy(data, original, jw_optional_size[0]);
    free(original);

    jw_release_optional_archives();
    pc_disc_shutdown();
    expect_fatal([] { JW_Get_AgbTarget_EditorLoader_data_p(); });
    puts("15 genuine optional members, all getters, minigame selection and malformed RARC bounds passed.");
}
