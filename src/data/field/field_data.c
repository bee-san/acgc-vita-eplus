#include "m_field_make.h"
#include "m_field_info.h"
#include "m_scene.h"
#ifdef TARGET_PC
#include <stddef.h>
#endif

extern mFM_move_actor_data_c broker_shop_actable[];
extern mFM_move_actor_data_c buggy_actable[];
extern mFM_move_actor_data_c event_notification_actable[];
extern mFM_move_actor_data_c fd0_actable[];
extern mFM_move_actor_data_c fd1_actable[];
extern mFM_move_actor_data_c fd2_actable[];
extern mFM_move_actor_data_c fd4_actable[];
extern mFM_move_actor_data_c fd_npc_land_actable[];
extern mFM_move_actor_data_c fgout_actable[];
extern mFM_move_actor_data_c kamakura_actable[];
extern mFM_move_actor_data_c museum_entrance_actable[];
extern mFM_move_actor_data_c museum_fish_actable[];
extern mFM_move_actor_data_c museum_fossil_actable[];
extern mFM_move_actor_data_c museum_insect_actable[];
extern mFM_move_actor_data_c museum_picture_actable[];
extern mFM_move_actor_data_c needlework_actable[];
extern mFM_move_actor_data_c npcRoom001_actable[];
extern mFM_move_actor_data_c playerRMM_actable[];
extern mFM_move_actor_data_c playerRMS_actable[];
extern mFM_move_actor_data_c playerRM_actable[];
extern mFM_move_actor_data_c player_select2_actable[];
extern mFM_move_actor_data_c player_select3_actable[];
extern mFM_move_actor_data_c player_select4_actable[];
extern mFM_move_actor_data_c player_select_actable[];
extern mFM_move_actor_data_c police_box_actable[];
extern mFM_move_actor_data_c post_office_actable[];
extern mFM_move_actor_data_c shop01_actable[];
extern mFM_move_actor_data_c shop02_actable[];
extern mFM_move_actor_data_c shop03_actable[];
extern mFM_move_actor_data_c shop04_1_actable[];
extern mFM_move_actor_data_c shop04_2_actable[];
extern mFM_move_actor_data_c start_demo1_actable[];
extern mFM_move_actor_data_c start_demo2_actable[];
extern mFM_move_actor_data_c start_demo3_actable[];
extern mFM_move_actor_data_c tent_actable[];
extern mFM_move_actor_data_c title_demo_actable[];
extern mFM_move_actor_data_c water_test_actable[];
extern mFM_move_actor_data_c reset_house_actable[];

#ifdef TARGET_PC
_Static_assert(sizeof(mFM_move_actor_data_c) == 24, "e+ actable record size");
_Static_assert(offsetof(mFM_move_actor_data_c, block_x) == 4, "e+ actable block offset");
_Static_assert(offsetof(mFM_move_actor_data_c, arg) == 16, "e+ actable argument offset");
_Static_assert(offsetof(mFM_move_actor_data_c, desired_block_kind) == 20, "e+ actable kind offset");

static unsigned int mFM_ReadActable16(const u8* p) {
    return (unsigned int)p[0] << 8 | p[1];
}

static unsigned int mFM_ReadActable32(const u8* p) {
    return (unsigned int)p[0] << 24 | (unsigned int)p[1] << 16 | (unsigned int)p[2] << 8 | p[3];
}

static void mFM_DecodeActable(mFM_move_actor_data_c* data, unsigned int bytes) {
    unsigned int offset;

    for (offset = 0; offset + sizeof(*data) <= bytes; offset += sizeof(*data)) {
        u8* raw = (u8*)data + offset;
        mFM_move_actor_data_c* record = (mFM_move_actor_data_c*)raw;

        record->name_id = mFM_ReadActable16(raw);
        record->block_x = (int)mFM_ReadActable32(raw + 4);
        record->block_z = (int)mFM_ReadActable32(raw + 8);
        record->arg = (s16)mFM_ReadActable16(raw + 16);
        record->desired_block_kind = mFM_ReadActable32(raw + 20);
    }
}

/* All 38 e+ actables are original BE byte assets, including the tables that
 * were C initializers in the USA port. Sizes are GAEJ01_01 symbol metadata,
 * include the sentinel, and bound every conversion without a sentinel walk. */
extern void mFM_InitActableEndian(void) {
    static int initialized;
    static const struct {
        mFM_move_actor_data_c* data;
        unsigned int bytes;
    } tables[] = {
        { broker_shop_actable, 0x48 },
        { buggy_actable, 0x30 },
        { event_notification_actable, 0x18 },
        { fd0_actable, 0x78 },
        { fd1_actable, 0x108 },
        { fd2_actable, 0xC0 },
        { fd4_actable, 0x60 },
        { fd_npc_land_actable, 0x60 },
        { fgout_actable, 0x18 },
        { kamakura_actable, 0x30 },
        { museum_entrance_actable, 0x48 },
        { museum_fish_actable, 0x30 },
        { museum_fossil_actable, 0x30 },
        { museum_insect_actable, 0x30 },
        { museum_picture_actable, 0x30 },
        { needlework_actable, 0x60 },
        { npcRoom001_actable, 0x18 },
        { playerRMM_actable, 0x30 },
        { playerRMS_actable, 0x30 },
        { playerRM_actable, 0x30 },
        { player_select2_actable, 0x30 },
        { player_select3_actable, 0x30 },
        { player_select4_actable, 0x30 },
        { player_select_actable, 0x30 },
        { police_box_actable, 0x30 },
        { post_office_actable, 0x30 },
        { shop01_actable, 0x48 },
        { shop02_actable, 0x48 },
        { shop03_actable, 0x48 },
        { shop04_1_actable, 0x48 },
        { shop04_2_actable, 0x60 },
        { start_demo1_actable, 0x60 },
        { start_demo2_actable, 0x60 },
        { start_demo3_actable, 0x60 },
        { tent_actable, 0x30 },
        { title_demo_actable, 0x180 },
        { water_test_actable, 0x18 },
        { reset_house_actable, 0x48 },
    };
    unsigned int i;

    if (initialized) {
        return;
    }
    for (i = 0; i < sizeof(tables) / sizeof(tables[0]); i++) {
        mFM_DecodeActable(tables[i].data, tables[i].bytes);
    }
    initialized = TRUE;
}
#endif

mFM_field_data_c data_fdd[SCENE_NUM] = {
    { mFI_FIELD_FG,
      4, 2,
      {
          { 0x0001, 0 }, { 0x0056, 0 }, { 0x00E7, 0 }, { 0x000B, 0 },
          { 0x00F1, 0 }, { 0x00F1, 0 }, { 0x00F5, 0 }, { 0x00F6, 0 },
      },
      fd0_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      5, 6,
      {
        { 0x0002, 0 }, { 0x0002, 0 }, { 0x0002, 0 }, { 0x0000, 0 }, { 0x0000, 0 },
        { 0x0003, 0 }, { 0x0040, 0 }, { 0x0003, 0 }, { 0x0000, 0 }, { 0x0000, 0 },
        { 0x0004, 0 }, { 0x0004, 0 }, { 0x0004, 0 }, { 0x0000, 0 }, { 0x0000, 0 },
        { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 },
        { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 },
        { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 }, { 0x0000, 0 },
      },
      fd1_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      5, 6,
      {
        { 0x0054, 0 }, { 0x011C, 0 }, { 0x011D, 0 }, { 0x0006, 0 }, { 0x0006, 0 },
        { 0x0007, 0 }, { 0x000C, 0 }, { 0x0005, 0 }, { 0x0109, 0 }, { 0x0006, 1 },
        { 0x0006, 0 }, { 0x0017, 0 }, { 0x0108, 0 }, { 0x000D, 0 }, { 0x0006, 0 },
        { 0x0054, 0 }, { 0x00F3, 0 }, { 0x0005, 0 }, { 0x0005, 0 }, { 0x0006, 0 },
        { 0x0115, 0 }, { 0x0005, 0 }, { 0x0005, 0 }, { 0x0005, 0 }, { 0x0006, 0 },
        { 0x0006, 0 }, { 0x0006, 0 }, { 0x0006, 0 }, { 0x0006, 0 }, { 0x0006, 0 },
      },
      fd2_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      4, 3,
      {
        { 0x015E, 0 }, { 0x015E, 0 }, { 0x015E, 0 }, { 0x015E, 0 },
        { 0x015E, 0 }, { 0x0129, 0 }, { 0x0128, 0 }, { 0x015E, 0 },
        { 0x015E, 0 }, { 0x015E, 0 }, { 0x015E, 0 }, { 0x015E, 0 },
      },
      water_test_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      1, 1,
      {
        { 0x0009, 0 },
      },
      NULL,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      5, 6,
      {
        { 0x0025, 0 }, { 0x0025, 0 }, { 0x0025, 1 }, { 0x0025, 1 }, { 0x0025, 1 },
        { 0x0025, 0 }, { 0x0025, 0 }, { 0x0028, 0 }, { 0x0031, 0 }, { 0x0025, 1 },
        { 0x0025, 0 }, { 0x0025, 0 }, { 0x0025, 0 }, { 0x0033, 0 }, { 0x0025, 1 },
        { 0x0025, 1 }, { 0x0067, 0 }, { 0x0025, 0 }, { 0x0066, 0 }, { 0x0025, 1 },
        { 0x0025, 1 }, { 0x002C, 0 }, { 0x0025, 0 }, { 0x0034, 0 }, { 0x0025, 1 },
        { 0x0025, 1 }, { 0x0067, 0 }, { 0x0025, 0 }, { 0x0066, 0 }, { 0x0025, 1 },
      },
      fd4_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_NPCROOM0,
      1, 1,
      {
        { 0x0015, 0 },
      },
      npcRoom001_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      7, 10,
      {
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0017, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
      },
      fd_npc_land_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      2, 2,
      {
        { 0x0002, 0 }, { 0x0002, 0 },
        { 0x0002, 0 }, { 0x0002, 0 },
      },
      fgout_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_SHOP0,
      1, 1,
      {
        { 0x0019, 0 },
      },
      shop01_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      1, 1,
      {
        { 0x001D, 0 }, 
      },
      NULL,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      1, 1,
      {
        { 0x001F, 0 },
      },
      NULL,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_BROKER_SHOP,
      1, 1,
      {
        { 0x0050, 0 },
      },
      broker_shop_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_NPCROOM_FIELD_TOOL_INSIDE,
      1, 1,
      {
        { 0x0015, 0 },
      },
      npcRoom001_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_POST_OFFICE,
      1, 1,
      {
        { 0x0051, 0 },
      },
      post_office_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_DEMO_STARTDEMO,
      1, 1,
      {
        { 0x0052, 0 },
      },
      start_demo1_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_DEMO_STARTDEMO2,
      1, 1,
      {
        { 0x0053, 0 },
      },
      start_demo2_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_POLICE_BOX,
      1, 1,
      {
        { 0x007E, 0 },
      },
      police_box_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_BUGGY,
      1, 1,
      {
        { 0x00C0, 0 },
      },
      buggy_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_DEMO_PLAYERSELECT,
      1, 1,
      {
        { 0x00C1, 0 },
      },
      player_select_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x00C2, 0 },
      },
      playerRMS_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x00C3, 0 },
      },
      playerRMM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x0012, 0 },
      },
      playerRM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_SHOP1,
      1, 1,
      {
        { 0x00E3, 0 },
      },
      shop02_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_SHOP2,
      1, 1,
      {
        { 0x00E6, 0 },
      },
      shop03_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_SHOP3_1,
      1, 1,
      {
        { 0x00E4, 0 },
      },
      shop04_1_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      3, 3,
      {
        { 0x00E2, 0 }, { 0x00E2, 0 }, { 0x00E2, 0 },
        { 0x00E2, 0 }, { 0x00E2, 0 }, { 0x00E2, 0 },
        { 0x00E2, 0 }, { 0x00E2, 0 }, { 0x00E2, 0 },
      },
      NULL,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_DEMO_PLAYERSELECT,
      1, 1,
      {
        { 0x00C1, 0 },
      },
      player_select2_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_DEMO_PLAYERSELECT,
      1, 1,
      {
        { 0x00C1, 0 },
      },
      player_select3_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_SHOP3_2,
      1, 1,
      {
        { 0x00E5, 0 },
      },
      shop04_2_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      3, 3,
      {
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
        { 0x0016, 0 }, { 0x0016, 0 }, { 0x0016, 0 },
      },
      event_notification_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_KAMAKURA,
      1, 1,
      {
        { 0x00EF, 0 },
      },
      kamakura_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      7, 8,
      {
        { 0x00D1, 1 }, { 0x00C9, 1 }, { 0x00C9, 1 }, { 0x00C9, 1 }, { 0x00C9, 1 }, { 0x00CA, 1 }, { 0x00D2, 1 },
        { 0x00CD, 1 }, { 0x00DC, 1 }, { 0x00A8, 1 }, { 0x0055, 1 }, { 0x00DD, 1 }, { 0x001C, 1 }, { 0x00D0, 1 },
        { 0x00CB, 1 }, { 0x0025, 1 }, { 0x0026, 1 }, { 0x00D6, 1 }, { 0x009D, 1 }, { 0x0040, 1 }, { 0x00CE, 1 },
        { 0x00CB, 1 }, { 0x004A, 0 }, { 0x0030, 0 }, { 0x003C, 1 }, { 0x0038, 1 }, { 0x003B, 1 }, { 0x00CE, 1 },
        { 0x00CC, 0 }, { 0x002A, 0 }, { 0x0035, 0 }, { 0x0021, 0 }, { 0x0022, 0 }, { 0x0030, 0 }, { 0x00CE, 1 },
        { 0x00CB, 0 }, { 0x00D9, 0 }, { 0x00BB, 0 }, { 0x003B, 0 }, { 0x00D3, 0 }, { 0x0035, 0 }, { 0x00CF, 0 },
        { 0x00ED, 0 }, { 0x00E8, 0 }, { 0x00F5, 0 }, { 0x00E9, 0 }, { 0x00FC, 0 }, { 0x00FD, 0 }, { 0x00EE, 0 },
        { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 },
      },
      title_demo_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_FG,
      7, 8,
      {
        { 0x00D1, 1 }, { 0x00C9, 1 }, { 0x00C9, 1 }, { 0x00C9, 1 }, { 0x00C9, 1 }, { 0x00CA, 1 }, { 0x00D2, 1 },
        { 0x00CD, 1 }, { 0x00DC, 1 }, { 0x00A8, 1 }, { 0x0055, 1 }, { 0x00DD, 1 }, { 0x001C, 1 }, { 0x00D0, 1 },
        { 0x00CB, 1 }, { 0x0025, 1 }, { 0x0026, 1 }, { 0x00D6, 1 }, { 0x009D, 1 }, { 0x0040, 1 }, { 0x00CE, 1 },
        { 0x00CB, 1 }, { 0x004A, 0 }, { 0x0030, 0 }, { 0x003C, 1 }, { 0x0038, 1 }, { 0x003B, 1 }, { 0x00CE, 1 },
        { 0x00CC, 0 }, { 0x002A, 0 }, { 0x0035, 0 }, { 0x0021, 0 }, { 0x0022, 0 }, { 0x0030, 0 }, { 0x00CE, 1 },
        { 0x00CB, 0 }, { 0x00D9, 0 }, { 0x00BB, 0 }, { 0x003B, 0 }, { 0x00D3, 0 }, { 0x0035, 0 }, { 0x00CF, 0 },
        { 0x00ED, 0 }, { 0x00E8, 0 }, { 0x00F5, 0 }, { 0x00E9, 0 }, { 0x00FC, 0 }, { 0x00FD, 0 }, { 0x00EE, 0 },
        { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 }, { 0x00C9, 0 },
      },
      title_demo_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_DEMO_PLAYERSELECT,
      1, 1,
      {
        { 0x00C1, 0 },
      },
      player_select4_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_MUSEUM_ENTRANCE,
      1, 1,
      {
        { BG_TYPE_ROM_MUSEUM1, 0 },
      },
      museum_entrance_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_MUSEUM_PAINTING,
      1, 1,
      {
        { BG_TYPE_ROM_MUSEUM2, 0 },
      },
      museum_picture_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_MUSEUM_FOSSIL,
      1, 1,
      {
        { BG_TYPE_ROM_MUSEUM3, 0 },
      },
      museum_fossil_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_MUSEUM_INSECT,
      1, 1,
      {
        { BG_TYPE_ROM_MUSEUM5, 0 },
      },
      museum_insect_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_MUSEUM_FISH,
      1, 1,
      {
        { 0x011A, 0 },
      },
      museum_fish_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x0012, 0 },
      },
      playerRM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x00C3, 0 },
      },
      playerRMM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x00C3, 0 },
      },
      playerRMM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x00C3, 0 },
      },
      playerRMM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x00C3, 0 },
      },
      playerRMM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x00C3, 0 },
      },
      playerRMM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_NEEDLEWORK,
      1, 1,
      {
        { 0x011F, 0 },
      },
      needlework_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_PLAYER0_ROOM,
      1, 1,
      {
        { 0x0012, 0 },
      },
      playerRMM_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_NPCROOM0,
      1, 1,
      {
        { 0x0015, 0 },
      },
      npcRoom001_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_DEMO_STARTDEMO3,
      1, 1,
      {
        { 0x0052, 0 },
      },
      start_demo3_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_LIGHTHOUSE,
      1, 1,
      {
        { 0x0164, 0 },
      },
      npcRoom001_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    { mFI_FIELD_ROOM_TENT,
      1, 1,
      {
        { 0x016F, 0 },
      },
      tent_actable,
      0x00000000,
      0x00000000,
      0x00000000,
      0x00000000 },
    // SCENE_RESET_HOUSE
    {
        mFI_FIELD_ROOM_RESET_HOUSE,
        1, 1,
        {
            { 0x0170, 0 }, // entry into data_combi_table
        },
        reset_house_actable,
        0x00000000,
        0x00000000,
        0x00000000,
        0x00000000,
    },
};
