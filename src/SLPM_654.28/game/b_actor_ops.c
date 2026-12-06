/* GAME.BIN (File 1 only): script ops on the player records. */

#include "common.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048BF89[];
extern u8 D_00389696[];
extern s32 D_0023BE14;

s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
void publish_authority_actor_terminal_snapshot_with_temporary_room_zero_and_action_one_thirty_candidate(DrawObjFull *p);

s32 script_op_selected_actor_transition_candidate(u32 *args) {
    if (Char_IsOutOfGame(&D_00476DD0[D_0048BF7D[0]], 0) != 0) {
        return 0;
    }
    D_0048BF89[0] = 1;
    D_00389696[0] = 1;
    publish_authority_actor_terminal_snapshot_with_temporary_room_zero_and_action_one_thirty_candidate(&D_00476DD0[D_0048BF7D[0]]);
    return 0;
}

s32 script_op_set_all_actor_byte54d(u32 *args) {
    s32 i;
    u8 v = args[0];

    for (i = 0; i < D_0023BE14; i++) {
        D_00476DD0[i].unk54D = v;
    }
    return 0;
}
