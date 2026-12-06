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

void func_006A09F0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006A4BD0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006A5640(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006B4590(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006CA6C0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006F8360(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_00703720(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_00712FD0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_00713CE0(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006A09A0(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006A4630(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006A4B80(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006A55F0(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006B4540(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

void func_006CA670(Thing *n) {
    FIELD(n, u8, 0xFEB) = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}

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

void func_006830A0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x32, 0);
}

void func_00683E60(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x32, 0);
}

void func_006F8330(Thing *t) {
    t->unk32 = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(t);
}

void func_00712FA0(Thing *t) {
    t->unk32 = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(t);
}

void func_006FC0C0(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    publish_actor_pending_interaction_code_candidate(other, 5);
}

void func_00714200(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    publish_actor_pending_interaction_code_candidate(other, 5);
}

void func_00685220(Thing *t) {
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 4);
}

void func_006A1BA0(Thing *t) {
    t->unk32 = 0xFF;
    tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(t);
}

s32 func_0066CDF0(u8 *p) {
    func_00566B90(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}

s32 func_00673EA0(u8 *p) {
    func_00566C30(*(s16 *)p, *(s8 *)(p + 4));
    return 0;
}

s32 func_006ED730(u8 *a, u8 *b) {
    a[0x39] = b[1];
    return 0;
}

s32 func_006F9940(u8 *a, u8 *b) {
    return !(b[0x54B] & 0x800);
}

void func_006F8730(u8 *a) {
    a[0xFEC] = 0;
    FIELD(a, s32, 0x1168)++;
    a[0xFEE] = 0;
    a[0xFEF] = 0;
}

void func_006F76E0(f32 *p, f32 x, f32 y, f32 z) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

s16 func_006B20F0(u8 *a) {
    return D_0073E700[a[2]];
}

void func_006C9550(void) {
    memset(D_00724030, 0, 0x200);
}

void clear_auxiliary_collision_boundary_work_40_bytes_candidate_006CE410(void) {
    memset(D_00386610, 0, 0x40);
}

void func_006A0A90(Thing *t) {
    FIELD(t, s32, 0xBB8) |= 0x10000000;
    func_006A0AB0(t);
}

void func_00713CC0(void) {
    func_00600A70();
}
