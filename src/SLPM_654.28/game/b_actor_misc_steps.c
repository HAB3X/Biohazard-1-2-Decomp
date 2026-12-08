/* GAME.BIN (File 1 only): small actor steps: enter a state and publish, the task digit compare, the player status bit script op and the per-state dispatch. */

#include "common.h"
#include "object.h"
#include "thing.h"

extern DrawObjFull D_00476DD0[];

int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
void Char_SaveStart(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 kind);

/* Tells whether four code digits match the four digits stored in the task. */
s32 compare_four_task_digit_bytes_against(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Puts the actor in action 1, substate 0xE1, saves its start state and publishes the change. */
void enter_actor_action_one_substate_e1(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xE1;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}

/* Script command: sets a flag on one of the first three player actors when it is active. */
s32 script_op_1ad_mark_active_first_three(u32 *args) {
    u32 n = args[0];
    DrawObjFull *o;

    if (n >= 3) {
        return 0;
    }
    o = &D_00476DD0[n];
    if (o->active == 0) {
        return 0;
    }
    FIELD(o, u8, 0x32) = 1;
    o->unkBA0 |= 0x400000;
    return 0;
}

/* In an online session, sends the actor's current action record. */
void func_006D34D0(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}
