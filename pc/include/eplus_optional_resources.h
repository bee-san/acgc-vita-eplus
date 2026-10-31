/* Generated from GAEJ01 Rev1 optional RARC metadata. No game bytes. */
#ifndef EPLUS_OPTIONAL_RESOURCES_H
#define EPLUS_OPTIONAL_RESOURCES_H
typedef struct { const char* name; unsigned int size; } EplusOptionalArchive;
typedef struct { unsigned int archive; const char* name; unsigned int size; } EplusOptionalMember;
static const EplusOptionalArchive eplus_optional_archives[] = {
    { "agb_data.arc.szs", 594176 },
    { "agb_game0.arc.szs", 166784 },
    { "agb_game1.arc.szs", 161536 },
    { "agb_game2.arc.szs", 172640 },
    { "agb_special.arc.szs", 78688 },
    { "picture_copy.arc.szs", 4352 },
};
static const EplusOptionalMember eplus_optional_members[] = {
    { 0, "npc_body.bin", 65536 },
    { 0, "npc_head.bin", 483328 },
    { 0, "npc_pal.bin", 7552 },
    { 0, "player_body.bin", 4096 },
    { 0, "player_head.bin", 32768 },
    { 0, "player_pal.bin", 512 },
    { 1, "mini_client0.bin", 114532 },
    { 1, "mini_child0.bin", 51948 },
    { 2, "mini_client1.bin", 114532 },
    { 2, "mini_child1.bin", 46708 },
    { 3, "mini_client2.bin", 114532 },
    { 3, "mini_child2.bin", 57812 },
    { 4, "editor_ldr_jpn.bin", 32716 },
    { 4, "editor_prg_jpn.bin", 45672 },
    { 5, "picture_copy.bti", 4128 },
};
#define EPLUS_OPTIONAL_ARCHIVE_COUNT (sizeof(eplus_optional_archives) / sizeof(eplus_optional_archives[0]))
#define EPLUS_OPTIONAL_MEMBER_COUNT (sizeof(eplus_optional_members) / sizeof(eplus_optional_members[0]))
#endif
