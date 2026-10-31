#include "pc_eplus_gci.h"
#include <string.h>

_Static_assert(sizeof(PCGCIHeader) == PC_EPLUS_GCI_HEADER_SIZE, "GCI header layout changed");
_Static_assert(sizeof(Save_t) == 0x2D800, "Expected e+ save layout");
_Static_assert(sizeof(Save) == 0x2E000, "Expected e+ sector alignment");
_Static_assert(PC_EPLUS_BACKUP_OFFSET + sizeof(Save) <= PC_EPLUS_TOWN_DATA_SIZE,
               "Town save blocks exceed the native e+ GCI");
_Static_assert(PC_EPLUS_ARAM_OFFSET + mCD_KEEP_DIARY_SIZE <= PC_EPLUS_MISC_SIZE,
               "Diary does not fit into native e+ miscellaneous data");
_Static_assert(PC_EPLUS_ARAM_OFFSET + mCD_KEEP_MAIL_SIZE <= mCD_MAIL_SAVE_SIZE,
               "Mail does not fit into its native e+ file");
_Static_assert(PC_EPLUS_ARAM_OFFSET + mCD_KEEP_ORIGINAL_SIZE <= mCD_ORIGINAL_SAVE_SIZE,
               "Designs do not fit into their native e+ file");

static void put16(void* ptr, u16 value) {
    u8* p = ptr;
    p[0] = value >> 8; p[1] = value;
}

static void put32(void* ptr, u32 value) {
    u8* p = ptr;
    p[0] = value >> 24; p[1] = value >> 16; p[2] = value >> 8; p[3] = value;
}

static u16 get16(const void* ptr) {
    const u8* p = ptr;
    return ((u16)p[0] << 8) | p[1];
}

static u32 get32(const void* ptr) {
    const u8* p = ptr;
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
}

static int valid_save(const u8* data) {
    const u32 version = get32(data + offsetof(Save_t, save_check.version));
    const u16 land = get16(data + offsetof(Save_t, land_info.id));
    return (version == 5 || version == 6) && (land & 0xFF00) == 0x3000 &&
           memcmp(data + offsetof(Save_t, save_check.code), "GAEJ", 4) == 0 &&
           get16(data + offsetof(Save_t, save_check.land_id)) == land &&
           pc_checksum_be(data, sizeof(Save), 0) == 0;
}

size_t pc_eplus_gci_data_size(pc_eplus_gci_kind kind) {
    switch (kind) {
    case PC_EPLUS_GCI_TOWN: return PC_EPLUS_TOWN_DATA_SIZE;
    case PC_EPLUS_GCI_MAIL: return mCD_MAIL_SAVE_SIZE;
    case PC_EPLUS_GCI_DESIGN: return mCD_ORIGINAL_SAVE_SIZE;
    default: return 0;
    }
}

const char* pc_eplus_gci_filename(pc_eplus_gci_kind kind) {
    switch (kind) {
    case PC_EPLUS_GCI_TOWN: return "DobutsunomoriE_MURA";
    case PC_EPLUS_GCI_MAIL: return "DobutsunomoriE_LT0";
    case PC_EPLUS_GCI_DESIGN: return "DobutsunomoriE_MD0";
    default: return "";
    }
}

void pc_eplus_gci_header(PCGCIHeader* header, pc_eplus_gci_kind kind, u32 seconds) {
    pc_eplus_gci_header_index(header, kind, 0, seconds);
}

int pc_eplus_gci_header_index(PCGCIHeader* header, pc_eplus_gci_kind kind, unsigned index, u32 seconds) {
    const char* name = pc_eplus_gci_filename(kind);
    if (!header || !pc_eplus_gci_data_size(kind) || index >= 5 || (kind == PC_EPLUS_GCI_TOWN && index)) return 0;
    memset(header, 0, sizeof(*header));
    memcpy(header->gameName, "GAEJ", 4);
    memcpy(header->company, "01", 2);
    memcpy(header->fileName, name, strlen(name));
    if (kind != PC_EPLUS_GCI_TOWN) header->fileName[strlen(name) - 1] = '0' + index;
    put32(&header->time, seconds);
    put32(&header->iconAddr, 0xFFFFFFFF);
    header->permission = 4;
    put16(&header->startBlock, 5);
    put16(&header->length, pc_eplus_gci_data_size(kind) / mCD_MEMCARD_SECTORSIZE);
    return 1;
}

int pc_eplus_gci_validate_header(const PCGCIHeader* header, pc_eplus_gci_kind kind) {
    return pc_eplus_gci_validate_header_index(header, kind, 0);
}

int pc_eplus_gci_validate_header_index(const PCGCIHeader* header, pc_eplus_gci_kind kind, unsigned index) {
    const char* name = pc_eplus_gci_filename(kind);
    size_t size = pc_eplus_gci_data_size(kind), len = strlen(name);
    char expected[32];
    if (!header || !size || index >= 5 || (kind == PC_EPLUS_GCI_TOWN && index)) return 0;
    memcpy(expected, name, len + 1);
    if (kind != PC_EPLUS_GCI_TOWN) expected[len - 1] = '0' + index;
    return size && memcmp(header->gameName, "GAEJ", 4) == 0 &&
           memcmp(header->company, "01", 2) == 0 &&
           memcmp(header->fileName, expected, len + 1) == 0 &&
           get16(&header->length) == size / mCD_MEMCARD_SECTORSIZE;
}

static void comment(u8* body, const Save_t* save) {
    static const char title[] = "Animal Forest e+";
    memcpy(body, title, sizeof(title) - 1);
    if (save) memcpy(body + 32, save->land_info.name, LAND_NAME_SIZE);
}

int pc_eplus_gci_encode_town(u8* body, size_t size, const Save_t* save,
                            const mCD_keep_diary_c* diary) {
    Save_t* main;
    mCD_keep_diary_c* stored_diary;
    if (!body || !save || size != PC_EPLUS_TOWN_DATA_SIZE) return 0;
    memset(body, 0, size);
    comment(body, save);
    stored_diary = (mCD_keep_diary_c*)(body + PC_EPLUS_ARAM_OFFSET);
    if (diary) memcpy(stored_diary, diary, sizeof(*diary));
    pc_save_bswap_keep_diary(stored_diary, PC_BSWAP_TO_BE);
    put16(&stored_diary->checksum, 0);
    put16(&stored_diary->checksum,
          pc_checksum_be((const u8*)stored_diary, mCD_KEEP_DIARY_SIZE, 0));
    main = (Save_t*)(body + PC_EPLUS_MAIN_OFFSET);
    memcpy(main, save, sizeof(*save));
    pc_save_bswap(main, PC_BSWAP_TO_BE);
    put16(&main->save_check.checksum, 0);
    put16(&main->save_check.checksum, pc_checksum_be((const u8*)main, sizeof(Save), 0));
    memcpy(body + PC_EPLUS_BACKUP_OFFSET, main, sizeof(Save));
    return 1;
}

int pc_eplus_gci_decode_town(const u8* body, size_t size, Save_t* save,
                            mCD_keep_diary_c* diary, int* used_backup) {
    const u8* data;
    int backup = 0;
    if (!body || !save || size != PC_EPLUS_TOWN_DATA_SIZE) return 0;
    data = body + PC_EPLUS_MAIN_OFFSET;
    if (!valid_save(data)) {
        data = body + PC_EPLUS_BACKUP_OFFSET;
        backup = 1;
        if (!valid_save(data)) return 0;
    }
    if (diary) {
        const u8* stored = body + PC_EPLUS_ARAM_OFFSET;
        if (pc_checksum_be(stored, mCD_KEEP_DIARY_SIZE, 0) != 0) return 0;
    }
    memcpy(save, data, sizeof(*save));
    pc_save_bswap(save, PC_BSWAP_FROM_BE);
    /* Original e+ loads version 5 with the saved auto-write time initialized
     * from the header; subsequent native saves write version 6. */
    if (save->save_check.version == 5)
        memcpy(&save->saved_auto_nwrite_time, &save->save_check.time, sizeof(lbRTC_time_c));
    if (diary) {
        const u8* stored = body + PC_EPLUS_ARAM_OFFSET;
        memcpy(diary, stored, sizeof(*diary));
        pc_save_bswap_keep_diary(diary, PC_BSWAP_FROM_BE);
    }
    if (used_backup) *used_backup = backup;
    return 1;
}

static size_t aux_size(pc_eplus_gci_kind kind) {
    if (kind == PC_EPLUS_GCI_MAIL) return mCD_KEEP_MAIL_SIZE;
    if (kind == PC_EPLUS_GCI_DESIGN) return mCD_KEEP_ORIGINAL_SIZE;
    return 0;
}

static size_t aux_struct_size(pc_eplus_gci_kind kind) {
    return kind == PC_EPLUS_GCI_MAIL ? sizeof(mCD_keep_mail_c) : sizeof(mCD_keep_original_c);
}

static void swap_aux(pc_eplus_gci_kind kind, void* block, pc_bswap_dir_t dir) {
    if (kind == PC_EPLUS_GCI_MAIL) pc_save_bswap_keep_mail(block, dir);
    else pc_save_bswap_keep_original(block, dir);
}

int pc_eplus_gci_encode_aux(pc_eplus_gci_kind kind, u8* body, size_t size,
                           const void* block, u16 file_generation) {
    u8* stored;
    size_t block_size = aux_size(kind);
    if (!body || !block || !block_size || size != pc_eplus_gci_data_size(kind)) return 0;
    memset(body, 0, size);
    comment(body, NULL);
    stored = body + PC_EPLUS_ARAM_OFFSET;
    memcpy(stored, block, aux_struct_size(kind));
    swap_aux(kind, stored, PC_BSWAP_TO_BE);
    put16(stored + 2, file_generation);
    put16(stored, 0);
    put16(stored, pc_checksum_be(stored, block_size, 0));
    return 1;
}

int pc_eplus_gci_decode_aux(pc_eplus_gci_kind kind, const u8* body, size_t size,
                           void* block, u16 expected_file_generation) {
    const u8* stored;
    size_t block_size = aux_size(kind);
    if (!body || !block || !block_size || size != pc_eplus_gci_data_size(kind)) return 0;
    stored = body + PC_EPLUS_ARAM_OFFSET;
    if (pc_checksum_be(stored, block_size, 0) != 0 ||
        (expected_file_generation && get16(stored + 2) != expected_file_generation)) return 0;
    memcpy(block, stored, aux_struct_size(kind));
    swap_aux(kind, block, PC_BSWAP_FROM_BE);
    return 1;
}
