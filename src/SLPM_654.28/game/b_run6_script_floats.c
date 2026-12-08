/* GAME.BIN (File 1 only): callback task and actor target transform script ops */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_00476DD0[];
extern u8 D_0048BF7D[];

/* Script command: stores a target position and facing in an actor (4 means the selected one). */
s32 script_op_set_actor_target_transform(u32 *args) {
    s32 id;
    u8 *t;

    id = args[0];
    if (id == 4) {
        id = D_0048BF7D[0];
    }
    t = D_00476DD0 + id * 0x10E0;
    *(f32 *)(t + 0xABC) = (f32)args[1];
    *(f32 *)(t + 0xAC0) = (f32)args[2];
    *(f32 *)(t + 0xAC4) = (f32)args[3];
    *(s32 *)(t + 0xAC8) = (s16)args[4];
    return 0;
}
