#!/usr/bin/env python3
"""Compare snapshot exporters with the actual e+ room-exit helpers.

Uses bounded host fixtures, not the complete save/actor ABI. The production
translation unit is separately checked with the Vita compiler.
"""
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def function(source, name):
    match = re.search(r"^[^\n;{}]*\b" + name + r"\([^;{}]*\)\s*\{", source, re.M)
    if not match:
        raise ValueError("missing function " + name)
    opening = source.index("{", match.start())
    depth, end = 1, opening + 1
    while depth:
        depth += (source[end] == "{") - (source[end] == "}")
        end += 1
    return source[match.start():end]


PRELUDE = r'''
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
typedef uint8_t u8;
typedef int16_t s16;
typedef uint64_t u64;
typedef uint16_t mActor_name_t;
typedef struct { float x,y,z; } xyz_t;
#define TRUE 1
#define FALSE 0
#define EMPTY_NO 0xFFFF
#define UT_X_NUM 16
#define UT_Z_NUM 16
#define mCoBG_LAYER0 0
#define mCoBG_LAYER1 1
#define mCoBG_LAYER2 2
#define mCoBG_LAYER_NUM 3
#define aMR_MIN_BOUND 1
#define aMR_MAX_BOUND 8
#define aMR_BOUNDS_OK(x,z) ((x)>=1 && (x)<=8 && (z)>=1 && (z)<=8)
#define aFTR_SHAPE_TYPEC 3
#define mFI_UT_WORLDSIZE_X_F 80.0f
#define mFI_UT_WORLDSIZE_Z_F 80.0f
#define mFI_UT_WORLDSIZE_HALF_X_F 40.0f
#define mFI_UT_WORLDSIZE_HALF_Z_F 40.0f
#define SCENE_COTTAGE_MY 99
#define mFI_FIELD_PLAYER0_ROOM 0x100
#define mFI_GET_TYPE(f) ((f)&0xF00)
#define ITEM_IS_FTR(name) (((name)&0xF000)==0x1000)
typedef struct { u64 ftr_switch; } Layer;
typedef struct { Layer layer_main, layer_upper; } Floor;
typedef struct { Floor floors[3]; struct { struct { Floor room; } cottage; } island; } Home;
typedef struct { Home homes[4]; mActor_name_t foreground[3][256]; } Save_t;
typedef struct { int scene; } MY_ROOM_ACTOR;
typedef MY_ROOM_ACTOR ACTOR;
typedef struct { ACTOR* my_room_actor_p; } Clip;
typedef struct {
    int layer; xyz_t position; u8 shape_type; mActor_name_t items[2],name; u8 switch_bit;
} FTR_ACTOR;
typedef struct { int unused; } aFTR_PROFILE;
static struct { struct { Save_t save; } save; Home* cur_island_house_p; } common_data;
static struct { FTR_ACTOR* ftr_actor_list; u8* used_list; int list_size; } l_aMR_work;
static MY_ROOM_ACTOR room;
static Clip clip = { &room };
static Clip* aMR_CLIP = &clip;
static FTR_ACTOR furniture[3];
static u8 used[3];
static int field_id = mFI_FIELD_PLAYER0_ROOM;
static int external_fg;
static Home external_house;
static mActor_name_t outside[3][256];
#define Common_Get(x) (common_data.x)
#define Save_Get(x) (common_data.save.save.x)
static int mFI_GetFieldId(void) { return field_id; }
static int mFI_GetPlayerHouseFloorNo(int scene) { return scene>=10 && scene<=12 ? scene-10 : -1; }
static mActor_name_t* mFI_BkNum2UtFGTop_layer(int x,int z,s16 layer) {
    (void)x;(void)z;return external_fg ? outside[layer] : Save_Get(foreground[layer]);
}
static aFTR_PROFILE* aMR_GetFurnitureProfile(mActor_name_t name) { (void)name;return NULL; }
static int aMR_UnitNum2FtrItemNoFtrID(mActor_name_t* name,int* id,int x,int z,s16 layer) {
    for(int i=0;i<l_aMR_work.list_size;i++) {
        FTR_ACTOR* f=&furniture[i];
        float px=f->position.x-(f->shape_type==aFTR_SHAPE_TYPEC ? 40.0f : 0.0f);
        float pz=f->position.z-(f->shape_type==aFTR_SHAPE_TYPEC ? 40.0f : 0.0f);
        if(used[i] && f->layer==layer && (int)(px/80)==x && (int)(pz/80)==z) {
            *name=f->name;*id=i;return TRUE;
        }
    }
    return FALSE;
}
'''

TESTS = r'''
static unsigned cells, switches;
static void put_cell(unsigned int off,unsigned short name,void* p) {
    assert(off<=sizeof(Save_t)-sizeof(name));memcpy((u8*)p+off,&name,sizeof(name));cells++;
}
static void put_switch(unsigned int off,unsigned long long bits,void* p) {
    assert(off<=sizeof(Save_t)-sizeof(bits));memcpy((u8*)p+off,&bits,sizeof(bits));switches++;
}
static void reset(void) {
    memset(&common_data,0,sizeof(common_data));memset(furniture,0,sizeof(furniture));
    memset(Save_Get(foreground),0xFF,sizeof(Save_Get(foreground)));
    l_aMR_work.ftr_actor_list=furniture;l_aMR_work.used_list=used;l_aMR_work.list_size=3;
    used[0]=used[1]=1;used[2]=0;
    furniture[0]=(FTR_ACTOR){0,{160,0,240},0,{0x2101,0x2202},0x1001,1};
    furniture[1]=(FTR_ACTOR){1,{400,0,480},3,{0x2303,EMPTY_NO},0x1002,0};
    furniture[2]=(FTR_ACTOR){0,{80,0,80},0,{0x2404,0x2505},0x1003,1};
    Save_Get(foreground[0][2+3*16])=furniture[0].name;
    Save_Get(foreground[1][4+5*16])=furniture[1].name;
    for(int h=0;h<4;h++) for(int f=0;f<3;f++) {
        Save_Get(homes[h]).floors[f].layer_main.ftr_switch=~(u64)0;
        Save_Get(homes[h]).floors[f].layer_upper.ftr_switch=~(u64)0;
    }
    field_id=mFI_FIELD_PLAYER0_ROOM;room.scene=10;aMR_CLIP=&clip;external_fg=0;
    cells=switches=0;
}
static void compare_exit_helpers(void) {
    Save_t live=common_data.save.save, expected, snapshot=live;
    FTR_ACTOR initial[3];memcpy(initial,furniture,sizeof(initial));
    /* Original exit saves switches before consuming the furniture's items. */
    aMR_SaveSwitchData(&room);
    for(int i=0;i<3;i++) if(used[i]) aMR_KeepItem2Fg(&furniture[i]);
    expected=common_data.save.save;
    common_data.save.save=live;memcpy(furniture,initial,sizeof(initial));
    aMR_pc_stored_cells(put_cell,&snapshot);aMR_pc_switch_tables(put_switch,&snapshot);
    assert(memcmp(&snapshot,&expected,sizeof(snapshot))==0);
    assert(memcmp(&common_data.save.save,&live,sizeof(live))==0);
    assert(memcmp(furniture,initial,sizeof(initial))==0);
    assert(cells==3 && switches==2);
    aMR_pc_stored_cells(NULL,&snapshot);aMR_pc_switch_tables(NULL,&snapshot);
}
int main(void) {
    reset();compare_exit_helpers();
    reset();room.scene=11;field_id=mFI_FIELD_PLAYER0_ROOM+2;compare_exit_helpers();
    reset();room.scene=SCENE_COTTAGE_MY;
    common_data.cur_island_house_p=&Save_Get(homes[3]);compare_exit_helpers();
    reset();Save_t snapshot=common_data.save.save, initial=snapshot;
    aMR_CLIP=NULL;aMR_pc_stored_cells(put_cell,&snapshot);aMR_pc_switch_tables(put_switch,&snapshot);
    assert(cells==0 && switches==0 && memcmp(&snapshot,&initial,sizeof(snapshot))==0);
    reset();snapshot=common_data.save.save;room.scene=SCENE_COTTAGE_MY;
    common_data.cur_island_house_p=&external_house;external_fg=1;
    aMR_pc_stored_cells(put_cell,&snapshot);aMR_pc_switch_tables(put_switch,&snapshot);
    assert(cells==0 && switches==0);
    reset();used[1]=0;furniture[0].position.x=-90;furniture[0].position.z=-90;
    snapshot=common_data.save.save;aMR_pc_stored_cells(put_cell,&snapshot);assert(cells==0);
    puts("e+ room snapshots match exit helpers for house floors and per-home cottage; live state preserved");
    return 0;
}
'''


def main():
    source = (ROOT / "src/actor/ac_my_room.c").read_text()
    names = ["aMR_GetLayerTopFg", "aMR_GetBitSwitchTable", "aMR_SaveOneFtrSwitchData",
             "aMR_SaveSwitchData", "aMR_Wpos2PlaceNumber", "aMR_KeepItem2Fg",
             "aMR_pc_save_offset", "aMR_pc_stored_cells", "aMR_pc_switch_tables"]
    with tempfile.TemporaryDirectory(prefix="eplus-room-snapshot-") as directory:
        path = Path(directory)
        (path / "test.c").write_text("\n".join([PRELUDE, *(function(source, n) for n in names), TESTS]))
        subprocess.run(["cc", "-std=c11", "-O1", "-g", "-fsanitize=address,undefined",
                        "-fno-omit-frame-pointer", str(path / "test.c"), "-o", str(path / "test")], check=True)
        subprocess.run([str(path / "test")], check=True)


if __name__ == "__main__":
    main()
