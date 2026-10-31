#ifndef PC_EPLUS_GCI_H
#define PC_EPLUS_GCI_H

#include "pc_save_bswap.h"
#include <stddef.h>

/* Native e+ memory-card file layouts. Mail/design storage is not embedded
 * into the town GCI as it was in the copied USA adapter. */
#define PC_EPLUS_GCI_HEADER_SIZE 64
#define PC_EPLUS_TOWN_DATA_SIZE mCD_LAND_SAVE_SIZE
#define PC_EPLUS_MISC_SIZE mCD_MISC_SAVE_SIZE
#define PC_EPLUS_MAIN_OFFSET PC_EPLUS_MISC_SIZE
#define PC_EPLUS_BACKUP_OFFSET (PC_EPLUS_MAIN_OFFSET + sizeof(Save))
#define PC_EPLUS_ARAM_OFFSET ALIGN_NEXT(sizeof(MemcardHeader_c) + 32, 32)

typedef enum {
    PC_EPLUS_GCI_TOWN,
    PC_EPLUS_GCI_MAIL,
    PC_EPLUS_GCI_DESIGN
} pc_eplus_gci_kind;

typedef struct {
    u8 gameName[4], company[2], unused, bannerFormat;
    u8 fileName[32];
    u32 time, iconAddr;
    u16 iconFormat, iconSpeed;
    u8 permission, copyTimes;
    u16 startBlock, length, unused2;
    u32 commentAddr;
} PCGCIHeader;

size_t pc_eplus_gci_data_size(pc_eplus_gci_kind kind);
const char* pc_eplus_gci_filename(pc_eplus_gci_kind kind);
void pc_eplus_gci_header(PCGCIHeader* header, pc_eplus_gci_kind kind, u32 gc_seconds);
int pc_eplus_gci_validate_header(const PCGCIHeader* header, pc_eplus_gci_kind kind);
int pc_eplus_gci_header_index(PCGCIHeader* header, pc_eplus_gci_kind kind, unsigned index, u32 seconds);
int pc_eplus_gci_validate_header_index(const PCGCIHeader* header, pc_eplus_gci_kind kind, unsigned index);

int pc_eplus_gci_encode_town(u8* body, size_t body_size, const Save_t* save,
                            const mCD_keep_diary_c* diary);
int pc_eplus_gci_decode_town(const u8* body, size_t body_size, Save_t* save,
                            mCD_keep_diary_c* diary, int* used_backup);
int pc_eplus_gci_encode_aux(pc_eplus_gci_kind kind, u8* body, size_t body_size,
                           const void* block, u16 file_generation);
int pc_eplus_gci_decode_aux(pc_eplus_gci_kind kind, const u8* body, size_t body_size,
                           void* block, u16 expected_file_generation);

#endif
