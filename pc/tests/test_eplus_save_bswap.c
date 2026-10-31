/* Compile on Linux with gcc -m32 -malign-double. The latter matches the
 * GameCube/Vita eight-byte alignment of u64 fields. No game assets required. */
#include "pc_save_bswap.h"
#include "pc_eplus_gci.h"
#include <assert.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void OSReport(const char* format, ...) { (void)format; }
void pc_log_error(const char* format, ...) { (void)format; }

static Save_t original, converted;
static mCD_keep_mail_c mail_original, mail_converted;
static mCD_keep_original_c design_original, design_converted;
static mCD_keep_diary_c diary_original, diary_converted;
static mCD_foreigner_c passport_original, passport_converted;

static unsigned random_state = 0x24681357;

static void equal_bytes(const char* label, const void* a, const void* b, size_t size) {
    const unsigned char *x = a, *y = b;
    size_t i;
    int count = 0;
    for (i = 0; i < size; ++i) {
        if (x[i] != y[i] && count++ < 16)
            fprintf(stderr, "%s mismatch +0x%zx: %02x != %02x\n", label, i, x[i], y[i]);
    }
    if (count) abort();
}
static void fill(void* ptr, size_t size) {
    unsigned char* p = ptr;
    while (size--) {
        random_state ^= random_state << 13;
        random_state ^= random_state >> 17;
        random_state ^= random_state << 5;
        *p++ = random_state;
    }
}

static void be16(void* ptr, unsigned value) {
    unsigned char* p = ptr;
    p[0] = value >> 8;
    p[1] = value;
}

static void be32(void* ptr, unsigned value) {
    unsigned char* p = ptr;
    p[0] = value >> 24;
    p[1] = value >> 16;
    p[2] = value >> 8;
    p[3] = value;
}

static void test_known_eplus_fields(void) {
    Private_c* p;
    memset(&converted, 0, sizeof(converted));
    p = &converted.private_data[0];
    be32(&p->inventory.wallet, 0x12345678);
    memset(p->inventory.item_conditions, 0x9A, sizeof(p->inventory.item_conditions));
    be16(&p->saved_mail_header.header[0], 0x0230);
    be32(&p->music_collected_bitfield[5], 0x87654321);
    be32(&p->aircheck_collect_bitfield[2], 0xFEDCBA98);
    be32(&p->furniture_collected_bitfield[44], 0x10203040);
    be16(&p->birthday_msg_info.msgs[3].time.year, 2003);
    be16(&p->new_music_card_scanned, 0x2345);
    be16(&converted.homes[2].island.islander_spawn_date.year, 2026);
    be32(&converted.homes[2].island.house_idx, 2);
    be16(&converted.add_npc.new_comer.new_comer_npc_id, 0x4321);
    be16(&converted.sick_info.id_gave_medicine[4].player_id, 0x5432);
    be16(&converted.monument_order.name, 0x6543);

    /* GC quest flags: type=1, kind=17, timed=1, progress=9,
     * reward=1, reserved=2. The year immediately follows at +2. */
    be16(&p->lost_item_quest.base, (1u << 14) | (17u << 8) | (1u << 7) | (9u << 3) | 4u | 2u);
    be16(&p->lost_item_quest.base.time_limit.year, 2003);
    pc_save_bswap(&converted, PC_BSWAP_FROM_BE);
    assert(p->inventory.wallet == 0x12345678);
    assert(p->inventory.item_conditions[0] == 0x9A);
    assert(p->inventory.item_conditions[14] == 0x9A);
    assert(p->saved_mail_header.header[0] == 0x0230);
    assert(p->music_collected_bitfield[5] == 0x87654321);
    assert(p->aircheck_collect_bitfield[2] == 0xFEDCBA98);
    assert(p->furniture_collected_bitfield[44] == 0x10203040);
    assert(p->birthday_msg_info.msgs[3].time.year == 2003);
    assert(p->new_music_card_scanned == 0x2345);
    assert(converted.homes[2].island.islander_spawn_date.year == 2026);
    assert(converted.homes[2].island.house_idx == 2);
    assert(converted.add_npc.new_comer.new_comer_npc_id == 0x4321);
    assert(converted.sick_info.id_gave_medicine[4].player_id == 0x5432);
    assert(converted.monument_order.name == 0x6543);
    assert(p->lost_item_quest.base.quest_type == 1);
    assert(p->lost_item_quest.base.quest_kind == 17);
    assert(p->lost_item_quest.base.time_limit_enabled == 1);
    assert(p->lost_item_quest.base.progress == 9);
    assert(p->lost_item_quest.base.give_reward == 1);
    assert(p->lost_item_quest.base.time_limit.year == 2003);
}

static u8 town_body[PC_EPLUS_TOWN_DATA_SIZE] ATTRIBUTE_ALIGN(32);
static u8 auxiliary_body[mCD_ORIGINAL_SAVE_SIZE] ATTRIBUTE_ALIGN(32);

static void test_gci_files(void) {
    PCGCIHeader header;
    int backup;
    unsigned slot, kind;
    memset(&original, 0, sizeof(original));
    memset(&diary_original, 0, sizeof(diary_original));
    memset(&mail_original, 0, sizeof(mail_original));
    memset(&design_original, 0, sizeof(design_original));
    original.land_info.id = 0x3067;
    original.save_check.version = 6;
    original.save_check.code = 0x4741454A;
    original.save_check.land_id = original.land_info.id;
    original.private_data[0].inventory.wallet = 98765;
    original.homes[3].island.house_idx = 3;
    original.private_data[0].saved_mail_header.header[0] = 0x230;
    original.monument_order.name = 0x1234;
    diary_original.entries[0][0].text[0] = 0x42;
    mail_original.mail[0][0].present = 0xC123;
    design_original.original[0][0].palette = 7;

    pc_eplus_gci_header(&header, PC_EPLUS_GCI_TOWN, 0x12345678);
    assert(pc_eplus_gci_validate_header(&header, PC_EPLUS_GCI_TOWN));
    assert(!pc_eplus_gci_validate_header(&header, PC_EPLUS_GCI_MAIL));
    assert(memcmp(header.gameName, "GAEJ", 4) == 0);
    assert(((u8*)&header.length)[0] == 0 && ((u8*)&header.length)[1] == 57);
    memcpy(header.gameName, "GAFE", 4);
    assert(!pc_eplus_gci_validate_header(&header, PC_EPLUS_GCI_TOWN));
    for (kind = PC_EPLUS_GCI_MAIL; kind <= PC_EPLUS_GCI_DESIGN; ++kind) {
        for (slot = 0; slot < 5; ++slot) {
            assert(pc_eplus_gci_header_index(&header, kind, slot, 1234));
            assert(pc_eplus_gci_validate_header_index(&header, kind, slot));
            assert(!pc_eplus_gci_validate_header_index(&header, kind, (slot + 1) % 5));
        }
        assert(!pc_eplus_gci_header_index(&header, kind, 5, 1234));
    }
    assert(!pc_eplus_gci_header_index(&header, PC_EPLUS_GCI_TOWN, 1, 1234));
    assert(!pc_eplus_gci_header_index(&header, (pc_eplus_gci_kind)99, 0, 1234));

    assert(pc_eplus_gci_encode_town(town_body, sizeof(town_body), &original, &diary_original));
    assert(pc_checksum_be(town_body + 0x10000, sizeof(Save), 0) == 0);
    assert(memcmp(town_body + 0x10000, town_body + 0x3E000, sizeof(Save)) == 0);
    assert(pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, &diary_converted, &backup));
    assert(backup == 0);
    assert(converted.private_data[0].inventory.wallet == 98765);
    assert(converted.homes[3].island.house_idx == 3);
    assert(converted.private_data[0].saved_mail_header.header[0] == 0x230);
    assert(converted.monument_order.name == 0x1234);
    assert(diary_converted.entries[0][0].text[0] == 0x42);
    /* Native checksums include the Save union's sector padding. */
    town_body[0x10000 + sizeof(Save_t) + 7] = 0x5A;
    be16(town_body + 0x10000 + offsetof(Save_t, save_check.checksum), 0);
    be16(town_body + 0x10000 + offsetof(Save_t, save_check.checksum),
         pc_checksum_be(town_body + 0x10000, sizeof(Save), 0));
    assert(pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, NULL, &backup));
    assert(backup == 0);
    town_body[0x10000 + sizeof(Save_t) + 8] ^= 0x40;
    assert(pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, NULL, &backup));
    assert(backup == 1);
    assert(pc_eplus_gci_encode_town(town_body, sizeof(town_body), &original, &diary_original));
    town_body[0x10000 + offsetof(Save_t, land_info)] ^= 0x40;
    assert(pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, NULL, &backup));
    assert(backup == 1);
    town_body[0x3E000 + offsetof(Save_t, land_info)] ^= 0x40;
    assert(!pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, NULL, NULL));

    /* A valid checksum cannot make another region's internal save ID valid. */
    assert(pc_eplus_gci_encode_town(town_body, sizeof(town_body), &original, &diary_original));
    memcpy(town_body + 0x10000 + offsetof(Save_t, save_check.code), "GAFE", 4);
    be16(town_body + 0x10000 + offsetof(Save_t, save_check.checksum), 0);
    be16(town_body + 0x10000 + offsetof(Save_t, save_check.checksum),
         pc_checksum_be(town_body + 0x10000, sizeof(Save), 0));
    assert(pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, NULL, &backup));
    assert(backup == 1);
    memcpy(town_body + 0x3E000, town_body + 0x10000, sizeof(Save));
    assert(!pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, NULL, NULL));

    original.save_check.version = 5;
    original.save_check.time.year = 2003;
    original.saved_auto_nwrite_time.year = 0;
    assert(pc_eplus_gci_encode_town(town_body, sizeof(town_body), &original, &diary_original));
    assert(pc_eplus_gci_decode_town(town_body, sizeof(town_body), &converted, NULL, NULL));
    assert(converted.saved_auto_nwrite_time.year == 2003);
    original.save_check.version = 6;

    assert(pc_eplus_gci_encode_aux(PC_EPLUS_GCI_MAIL, auxiliary_body, mCD_MAIL_SAVE_SIZE,
                                  &mail_original, original.land_info.id));
    assert(pc_eplus_gci_decode_aux(PC_EPLUS_GCI_MAIL, auxiliary_body, mCD_MAIL_SAVE_SIZE,
                                  &mail_converted, original.land_info.id));
    assert(mail_converted.mail[0][0].present == 0xC123);
    assert(!pc_eplus_gci_decode_aux(PC_EPLUS_GCI_MAIL, auxiliary_body, mCD_MAIL_SAVE_SIZE,
                                   &mail_converted, 0x9876));
    auxiliary_body[PC_EPLUS_ARAM_OFFSET + 5] ^= 1;
    assert(!pc_eplus_gci_decode_aux(PC_EPLUS_GCI_MAIL, auxiliary_body, mCD_MAIL_SAVE_SIZE,
                                   &mail_converted, original.land_info.id));
    assert(pc_eplus_gci_encode_aux(PC_EPLUS_GCI_DESIGN, auxiliary_body, sizeof(auxiliary_body),
                                  &design_original, original.land_info.id));
    assert(pc_eplus_gci_decode_aux(PC_EPLUS_GCI_DESIGN, auxiliary_body, sizeof(auxiliary_body),
                                  &design_converted, original.land_info.id));
    assert(design_converted.original[0][0].palette == 7);
}

int main(void) {
    int i;
    _Static_assert(sizeof(void*) == 4, "Use the 32-bit host toolchain");
    _Static_assert(sizeof(Save_t) == 0x2D800, "e+ save layout must match the disc build");
    _Static_assert(sizeof(Save) == 0x2E000, "e+ save sectors changed");
    _Static_assert(offsetof(Save_t, add_npc) == 0x24490, "e+ invited NPC layout changed");
    _Static_assert(offsetof(Save_t, rnd_hash) == 0x2D7E8, "e+ trailing layout changed");
    test_known_eplus_fields();
    test_gci_files();
    for (i = 0; i < 64; ++i) {
#define ROUNDTRIP(type, a, b, fn) do { \
    fill(&(a), sizeof(type)); (b) = (a); \
    fn(&(b), PC_BSWAP_FROM_BE); fn(&(b), PC_BSWAP_TO_BE); \
    equal_bytes(#type, &(a), &(b), sizeof(type)); \
} while (0)
        ROUNDTRIP(Save_t, original, converted, pc_save_bswap);
        ROUNDTRIP(mCD_keep_mail_c, mail_original, mail_converted, pc_save_bswap_keep_mail);
        ROUNDTRIP(mCD_keep_original_c, design_original, design_converted, pc_save_bswap_keep_original);
        ROUNDTRIP(mCD_keep_diary_c, diary_original, diary_converted, pc_save_bswap_keep_diary);
        ROUNDTRIP(mCD_foreigner_c, passport_original, passport_converted, pc_save_bswap_foreigner);
#undef ROUNDTRIP
    }
    puts("e+ GCI layouts, header identities, corruption recovery, known fields and 64 randomized roundtrips passed");
    return 0;
}
