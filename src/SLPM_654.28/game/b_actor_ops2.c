/* GAME.BIN (File 1 only): script ops on the player records and the room's extra object slots. */

#include "common.h"
#include "object.h"

/* One of the room's extra object slots (D_00395720[32], 0x3C bytes each). */
typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x21];
    s32 flags;
    u8 unk28[0x14];
} ExtraSlot;

extern ExtraSlot D_00395720[32];
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048C019[];

void clear_gameplay_ui_owner_gate_and_close_candidate(void);

/* Script command: clears flag 0x10 on the active room slot with the given id. */
s32 script_op_clear_resource_flag10(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 0x20; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x10;
            break;
        }
    }
    return 0;
}

/* Script command: sets flag 0x20 on the active room slot with the given id. */
s32 script_op_set_resource_flag20(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 0x20; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x20;
            break;
        }
    }
    return 0;
}

/* Script command: stores a byte in one actor's field at 0x54D. */
s32 script_op_store_actor_byte54d(u32 *args) {
    u8 v = args[1];

    D_00476DD0[args[0]].unk54D = v;
    return 0;
}

/* Script command: sets flag 0x400 on the selected actor and closes the gameplay interface. */
s32 script_op_set_selected_actor_flag400(u32 *args) {
    D_00476DD0[D_0048BF7D[0]].unkBA4 |= 0x400;
    D_0048C019[0] |= 3;
    clear_gameplay_ui_owner_gate_and_close_candidate();
    return 0;
}

/* Script command: sets flag 0x80000 on one of the four player actors (4 means the selected one). */
s32 script_op_set_bounded_actor_flag80000(u32 *args) {
    u32 n = args[0];

    if (n == 4) {
        n = D_0048BF7D[0];
    }
    if (n < 4) {
        D_00476DD0[n].unkBA4 |= 0x80000;
    }
    return 0;
}
