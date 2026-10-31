#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "c_keyframe.h"

typedef struct {
    uint32_t before;
    s_xyz joints[3];
    uint32_t after;
} GuardedJoints;

static int angle_close(s16 actual, s16 expected) {
    /* The original float conversion truncates; host excess precision can
     * differ by one binary-angle unit, including at the signed wrap. */
    int delta = (s16)((u16)actual - (u16)expected);
    return delta >= -1 && delta <= 1;
}

int main(void) {
    unsigned checks = 0;
    for (int count = 1; count <= 4; ++count) {
        cKF_Skeleton_R_c skeleton = { .num_joints = 2, .num_shown_joints = 2 };
        cKF_SkeletonInfo_R_c infos[4] = { 0 };
        cKF_SkeletonInfo_R_c* pointers[4];
        cKF_Animation_R_c animations[4] = { 0 };
        GuardedJoints current[4] = { 0 }, target[4] = { 0 };
        u8 flags[4][3] = { 0 };
        s16 fixed[4][9] = { 0 };
        s8 parts[3] = { count - 1, count - 1, 0 };
        int state[4] = { -1, -1, -1, -1 };
        for (int i = 0; i < 4; ++i) {
            current[i].before = target[i].before = 0x12345678;
            current[i].after = target[i].after = 0x87654321;
            fixed[i][0] = 100 * i + 10;
            fixed[i][1] = 100 * i + 20;
            fixed[i][2] = 100 * i + 30;
            for (int j = 3; j < 9; ++j) fixed[i][j] = i * 900;
            animations[i].flag_table = flags[i];
            animations[i].fixed_table = fixed[i];
            animations[i].frames = 5;
            infos[i].skeleton = &skeleton;
            infos[i].animation = &animations[i];
            infos[i].current_joint = current[i].joints;
            infos[i].target_joint = target[i].joints;
            infos[i].frame_control = (cKF_FrameControl_c){
                .start_frame = 1, .end_frame = 5, .max_frames = 5,
                .speed = 0.5f, .current_frame = 1, .mode = cKF_FRAMECONTROL_REPEAT
            };
            pointers[i] = &infos[i];
        }
        for (int frame = 0; frame < 100; ++frame) {
            cKF_SkeletonInfo_R_Multi_combine_play(state, pointers, parts, count);
            assert(current[0].joints[0].x == 100 * (count - 1) + 10);
            assert(current[0].joints[0].y == 100 * (count - 1) + 20);
            assert(current[0].joints[0].z == 100 * (count - 1) + 30);
            /* Constant animation rotations are degree*10. A quarter turn is
             * 16384 binary-angle units, independent of the production macro. */
            s16 rotation = (s16)((count - 1) * 16384);
            assert(angle_close(current[0].joints[1].x, rotation));
            assert(angle_close(current[0].joints[1].y, rotation));
            assert(angle_close(current[0].joints[1].z, rotation));
            assert(current[0].joints[2].x == 0 && current[0].joints[2].y == 0 && current[0].joints[2].z == 0);
            for (int i = 0; i < 4; ++i) {
                assert(pointers[i] == &infos[i]);
                assert(((uintptr_t)pointers[i] & 3) == 0);
                assert(current[i].before == 0x12345678 && current[i].after == 0x87654321);
                assert(target[i].before == 0x12345678 && target[i].after == 0x87654321);
                assert(infos[i].frame_control.current_frame >= 1 && infos[i].frame_control.current_frame <= 5);
                if (i < count) assert(state[i] >= cKF_STATE_NONE && state[i] <= cKF_STATE_CONTINUE);
                else assert(state[i] == -1);
            }
            ++checks;
        }
    }
    printf("%u animation updates (1-4 layers): selected joints, frame progress, pointers and guards intact.\n", checks);
    return 0;
}
