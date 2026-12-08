/* GAME.BIN (File 2 only): small functions of File 2's own code (no File 1 twin): empty ones and per-kind adapters that
   hand an actor on to the shared tick or state functions. */

#include "common.h"
#include "thing.h"

typedef struct NpcCycle NpcCycle;

void tick_actor_related_record_retry_sequence_candidate(Thing *n, NpcCycle *c);
void tick_actor_saved_transform_restore_sequence_candidate(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void publish_actor_pending_interaction_code_candidate(Thing *t, s32 code);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(Thing *t);

extern s16 D_0073E700[];
extern u8 D_00724030[];
extern u8 D_00386610[];

void func_00566B90(s32 a, s32 b);
void func_00566C30(s32 a, s32 b);
void func_006A0AB0(Thing *t);
void func_00600A70(void);
void *memset(void *dst, s32 c, u32 n);

/* Steps the actor's retry sequence. */
void func_006A09F0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_006A4BD0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_006A5640(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_006B4590(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_006CA6C0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_006F8360(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_00703720(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_00712FD0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Steps the actor's retry sequence. */
void func_00713CE0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Shows the actor, sets its mode to 2 and steps its retry sequence. */
void func_006A09A0(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Shows the actor, sets its mode to 2 and steps its retry sequence. */
void func_006A4630(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Shows the actor, sets its mode to 2 and steps its retry sequence. */
void func_006A4B80(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Shows the actor, sets its mode to 2 and steps its retry sequence. */
void func_006A55F0(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Shows the actor, sets its mode to 2 and steps its retry sequence. */
void func_006B4540(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Shows the actor, sets its mode to 2 and steps its retry sequence. */
void func_006CA670(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* Shows the actor, sets its mode to 2 and steps its retry sequence. */
void func_00713C90(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

/* (empty) */
void func_006B5390(void) {
}

/* (empty) */
void func_006D6CC0(void) {
}

/* (empty) */
void func_00703730(void) {
}

/* Moves to the next phase and starts motion 0x32. */
void func_006830A0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x32, 0);
}

/* Moves to the next phase and starts motion 0x32. */
void func_00683E60(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x32, 0);
}

/* Clears the actor's target and steps its saved-position restore sequence. */
void func_006F8330(Thing *t) {
    t->unk32 = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(t);
}

/* Clears the actor's target and steps its saved-position restore sequence. */
void func_00712FA0(Thing *t) {
    t->unk32 = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(t);
}

/* Resets the actor to kind 3 and tells the other actor to wait for an interaction (code 5). */
void func_006FC0C0(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    publish_actor_pending_interaction_code_candidate(other, 5);
}

/* Resets the actor to kind 3 and tells the other actor to wait for an interaction (code 5). */
void func_00714200(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    publish_actor_pending_interaction_code_candidate(other, 5);
}

/* Saves the actor's previous state and enters state 1 with parameter 4. */
void func_00685220(Thing *t) {
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 4);
}

/* Clears the actor's target and steps its primary motion sequence. */
void func_006A1BA0(Thing *t) {
    t->unk32 = 0xFF;
    tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(t);
}

/* Script command: runs a routine with a halfword and a byte from the command. */
s32 func_0066CDF0(u8 *p) {
    func_00566B90(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}

/* Script command: runs a second routine with a halfword and a byte from the command. */
s32 func_00673EA0(u8 *p) {
    func_00566C30(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}

/* Script command: copies one byte of the command into a record. */
s32 func_006ED730(u8 *a, u8 *b) {
    a[0x39] = b[1];
    return 0;
}

/* Tells whether flag 0x800 is clear in the record. */
s32 func_006F9940(u8 *a, u8 *b) {
    return !(b[0x54B] & 0x800);
}

/* Stores x, y and z in a vector. */
void func_006F76E0(f32 *p, f32 x, f32 y, f32 z) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

/* Returns the table entry for a record's third byte. */
s16 func_006B20F0(u8 *a) {
    return D_0073E700[a[2]];
}

/* Clears a 0x200-byte work area. */
void func_006C9550(void) {
    memset(D_00724030, 0, 0x200);
}

/* Clears the 0x40-byte collision boundary work area. */
void clear_auxiliary_collision_boundary_work(void) {
    memset(D_00386610, 0, 0x40);
}

/* Sets flag 0x10000000 on the actor and runs func_006A0AB0. */
void func_006A0A90(Thing *t) {
    FIELD(t, s32, 0xBB8) |= 0x10000000;
    func_006A0AB0(t);
}

/* Calls func_00600A70. */
void func_00713CC0(void) {
    func_00600A70();
}
