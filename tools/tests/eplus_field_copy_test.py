#!/usr/bin/env python3
"""Run the actual e+ structure-copy functions with bounded host fixtures.

This checks shape compatibility and absence of live-town side effects. The small
Save_t fixture contains only the foreground cells these functions access; this
does not validate the complete save ABI or claim an in-game save test.
"""

import argparse
from pathlib import Path
import re
import shlex
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[2]


def function(source, name):
    match = re.search(r"^(?:static|extern)\s+[^\n]*\b" + name + r"\(", source, re.M)
    if not match:
        raise ValueError(f"missing source function {name}")
    opening = source.index("{", match.start())
    depth = 1
    cursor = opening + 1
    while depth:
        if source[cursor] == "{":
            depth += 1
        elif source[cursor] == "}":
            depth -= 1
        cursor += 1
    return source[match.start():cursor]


def defines(path, names):
    source = path.read_text()
    result = []
    for name in names:
        match = re.search(r"^#define " + re.escape(name) + r"(?:\([^\n]*?\))?\s[^\n]+", source, re.M)
        if not match:
            raise ValueError(f"missing constant {name}")
        result.append(match.group())
    return "\n".join(result)


HARNESS = r'''
typedef struct { mActor_name_t items[UT_Z_NUM][UT_X_NUM]; } FgFixture;
typedef struct { FgFixture fg[FG_BLOCK_Z_NUM][FG_BLOCK_X_NUM]; } Save_t;
static unsigned keeps, deposits, collisions, snow_clears;
static void mPB_keep_item(mActor_name_t item) { (void)item; keeps++; }
static void mSN_ClearSnowman(mActor_name_t* item) { (void)item; snow_clears++; }
static void mFI_BkUtNum2DepositOFF(int bx, int bz, int ux, int uz) {
    (void)bx; (void)bz; (void)ux; (void)uz; deposits++;
}
static void mCoBG_Ut2SetDefaultOffset(int x, int z) { (void)x; (void)z; collisions++; }
static mActor_name_t mFM_GetReseveName(int bx, int bz) { return 0x6800 + bz * 7 + bx; }
static void reset_callbacks(void) { keeps = deposits = collisions = snow_clears = 0; }
static void assert_pure(void) { assert(keeps == 0 && deposits == 0 && collisions == 0 && snow_clears == 0); }
'''


TESTS = r'''
int main(void) {
    mActor_name_t initial[UT_TOTAL_NUM], live[UT_TOTAL_NUM], copy[UT_TOTAL_NUM];
    Save_t original, actual, expected;
    unsigned cases = 0, structures = 0;
    int i, x, z, type, destroy;
    for (i = 0; i < UT_TOTAL_NUM; i++) initial[i] = 0x1000 + i;
    for (type = 0; type < 14; type++) {
        for (x = -2; x <= UT_X_NUM + 1; x++) {
            for (z = -2; z <= UT_Z_NUM + 1; z++) {
                for (destroy = 0; destroy <= 1; destroy++) {
                    memcpy(live, initial, sizeof live);
                    memcpy(copy, initial, sizeof copy);
                    reset_callbacks();
                    int live_result = mFI_ChangeFgStructure(live, 0x5804, 0xFFFF, 2, 3, x, z, destroy, type, FALSE);
                    unsigned writes = 0;
                    for (i = 0; i < UT_TOTAL_NUM; i++) writes += live[i] != initial[i];
                    assert(deposits == writes && collisions == writes);
                    assert(keeps == (destroy ? 0 : writes));
                    reset_callbacks();
                    int copy_result = mFI_ChangeFgStructure(copy, 0x5804, 0xFFFF, 2, 3, x, z, destroy, type, TRUE);
                    assert(copy_result == live_result);
                    assert(memcmp(copy, live, sizeof copy) == 0);
                    assert_pure();
                    cases++;
                }
            }
        }
    }
    for (z = 0; z < FG_BLOCK_Z_NUM; z++) {
        for (x = 0; x < FG_BLOCK_X_NUM; x++) memcpy(original.fg[z][x].items, initial, sizeof initial);
    }
    for (mActor_name_t name = STRUCTURE_START; name < STRUCTURE_END; name++) {
        type = l_structure_set_type[name - STRUCTURE_START];
        for (x = 1; x <= FG_BLOCK_X_NUM; x++) {
            for (z = 1; z <= FG_BLOCK_Z_NUM; z++) {
                actual = expected = original;
                reset_callbacks();
                int result = mFI_RemoveFGStructure_copy(&actual, name, x, z, 6, 7);
                assert_pure();
                if (type < 14) {
                    mActor_name_t replacement = type >= 7 ? mFM_GetReseveName(x, z) : EMPTY_NO;
                    assert(result == mFI_ChangeFgStructure(expected.fg[z-1][x-1].items[0], replacement, EMPTY_NO,
                                                         x, z, 6, 7, TRUE, type, FALSE));
                } else {
                    assert(result == FALSE);
                }
                assert(memcmp(&actual, &expected, sizeof actual) == 0);
                structures++;
            }
        }
    }
    static const int invalid_blocks[][2] = {{0, 1}, {1, 0}, {-1, 1}, {1, -1},
                                            {FG_BLOCK_X_NUM + 1, 1}, {1, FG_BLOCK_Z_NUM + 1}};
    static const mActor_name_t invalid_names[] = {0, 0x5000, STRUCTURE_START-1, STRUCTURE_END, 0xFFFF};
    actual = original;
    reset_callbacks();
    assert(mFI_RemoveFGStructure_copy(NULL, STRUCTURE_START + 4, 1, 1, 6, 7) == FALSE);
    for (i = 0; i < (int)(sizeof invalid_blocks / sizeof *invalid_blocks); i++) {
        assert(mFI_RemoveFGStructure_copy(&actual, STRUCTURE_START + 4, invalid_blocks[i][0], invalid_blocks[i][1], 6, 7) == FALSE);
    }
    for (i = 0; i < (int)(sizeof invalid_names / sizeof *invalid_names); i++) {
        assert(mFI_RemoveFGStructure_copy(&actual, invalid_names[i], 1, 1, 6, 7) == FALSE);
    }
    assert(memcmp(&actual, &original, sizeof actual) == 0);
    assert_pure();
    printf("%u shape/boundary cases; %u structure/block cases; invalid input guards passed\n", cases, structures);
    return 0;
}
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default="cc", help="host C compiler command")
    args = parser.parse_args()
    source = (ROOT / "src/game/m_field_info.c").read_text()
    table = re.search(r"^static u8 l_structure_set_type\[[\s\S]*?^};", source, re.M)
    if not table:
        raise ValueError("missing structure type table")
    constants = defines(ROOT / "include/m_field_make.h", ["BLOCK_X_NUM", "BLOCK_Z_NUM", "FG_BLOCK_X_NUM", "FG_BLOCK_Z_NUM",
                                                          "UT_BASE_NUM", "UT_X_NUM", "UT_Z_NUM", "UT_TOTAL_NUM"])
    constants += "\n" + defines(ROOT / "include/m_name_table.h", ["STRUCTURE_START", "STRUCTURE_END", "EMPTY_NO", "RSV_NO", "RSV_WALL_NO"])
    constants += "\n" + defines(ROOT / "src/game/m_field_info.c", ["mFI_SET_SKIP", "mFI_SET_FILL", "mFI_SET_MAIN"])
    prelude = "#include <assert.h>\n#include <stdint.h>\n#include <stdio.h>\n#include <string.h>\n"
    prelude += "typedef uint8_t u8;\ntypedef uint16_t mActor_name_t;\n#define TRUE 1\n#define FALSE 0\n#define VERSION 1\n"
    functions = [function(source, name) for name in ["mFI_GetUtNum", "mFI_SetFGStructureKeep", "mFI_ChangeFgStructureUnit", "mFI_ChangeFgStructure", "mFI_RemoveFGStructure_copy"]]
    with tempfile.TemporaryDirectory(prefix="eplus-field-copy-") as directory:
        c_path = Path(directory) / "test.c"
        exe_path = Path(directory) / "test"
        c_path.write_text("\n".join([prelude, constants, HARNESS, table.group(), *functions, TESTS]))
        command = shlex.split(args.cc) + ["-std=c11", "-O1", "-g", "-fsanitize=address,undefined", "-fno-omit-frame-pointer", str(c_path), "-o", str(exe_path)]
        subprocess.run(command, check=True)
        subprocess.run([str(exe_path)], check=True)


if __name__ == "__main__":
    main()
