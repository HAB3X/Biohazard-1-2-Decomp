#include "common.h"
#include "thing.h"

extern void (*jtbl_24A580[2])(Thing *t);
extern void (*jtbl_24A5A8[2])(Thing *t);
extern void (*jtbl_24A5B8[2])(Thing *t);
extern void (*jtbl_24A298[2])(Thing *t);
extern void (*jtbl_24A578[2])(Thing *t);
extern void (*jtbl_24A5B0[2])(Thing *t);
extern void (*jtbl_24A3E8[2])(Thing *t);
extern void (*jtbl_0074E9E0[])(Thing *t);
extern u8 D_0071A004[];
extern u8 D_0071A005[];
extern u8 D_003967D6[];
typedef struct NpcCycle NpcCycle;
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void tick_actor_related_record_retry_sequence_candidate(Thing *n, NpcCycle *c);
s32 func_00702680(f32 range);
s32 func_00708B20(f32 range);
void clear_work_byte45_bit20_candidate(u8 *w);
s32 func_00615CB0(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);

/* Counts the actor's timer down by one while it is above zero. */
void func_005EA0C0(Thing *t) {
    /* match: the first read goes through an integer address so the store does not share its base register. */
    s16 n = *(s16 *)((s32)t + 0xD58);

    if (n > 0) {
        FIELD(t, s16, 0xD58) = n - 1;
    }
}

/* Copies two actor values into the shared work bytes and clears a bit of the work record. */
void func_006EFB60(Thing *t, u8 *w) {
    D_0071A005[0] = w[0x45];
    D_0071A004[0] = t->unkC26;
    clear_work_byte45_bit20_candidate(w);
}

/* Clears an actor field and runs the handler for its current substate. */
void func_006FE5E0(Thing *t) {
    t->unkC2C = 0;
    jtbl_24A580[t->act[1]](t);
}

/* Clears an actor field and runs the handler for its current substate. */
void func_00703ED0(Thing *t) {
    t->unkC2C = 0;
    jtbl_24A5A8[t->act[1]](t);
}

/* Clears an actor field and runs the handler for its current substate. */
void func_007043D0(Thing *t) {
    t->unkC2C = 0;
    jtbl_24A5B8[t->act[1]](t);
}

/* Sets flag 1 on the actor and runs the handler for its current substate. */
void func_006D4680(Thing *t) {
    FIELD(t, u32, 0xCB0) |= 1;
    jtbl_24A298[t->act[1]](t);
}

/* Sets flag 1 on the actor and runs the handler for its current substate. */
void func_00701BC0(Thing *t) {
    FIELD(t, u32, 0xCB0) |= 1;
    jtbl_24A578[t->act[1]](t);
}

/* Sets flags 0x201 on the actor and runs the handler for its current substate. */
void func_00708010(Thing *t) {
    FIELD(t, u32, 0xCB0) |= 0x201;
    jtbl_24A5B0[t->act[1]](t);
}

/* Sets flags 0x209 on the actor, clears its target and runs the handler for its current substate. */
void func_006F1A10(Thing *t) {
    FIELD(t, u32, 0xCB0) |= 0x209;
    t->unk32 = 0xFF;
    jtbl_24A3E8[t->act[1]](t);
}

/* Sets the actor's control value to 1 and its flags to 0x209, then runs the handler for its current action. */
void func_006F1FE0(Thing *t) {
    FIELD(t, s16, 0x546) = 1;
    FIELD(t, u32, 0xCB0) = 0x209;
    jtbl_0074E9E0[t->act[0]](t);
}

/* Tells whether the check against a 40-unit range succeeds. */
s32 func_00702650(void) {
    return func_00702680(40.0f) != 0;
}

/* Tells whether the check against a 40-unit range succeeds. */
s32 func_00708AF0(void) {
    return func_00708B20(40.0f) != 0;
}

/* Tells whether the actor's entry in a table has the value 0x13. */
s32 func_0063DF50(Thing *t) {
    return *(u16 *)(D_003967D6 + FIELD(t, u8, 0xC8C) * 60) == 0x13;
}

/* Script command: runs a routine with the first value and two 0xFF arguments. */
s32 func_006E9AA0(void *a, u8 *p) {
    func_00615CB0(a, 1, 0, p[0], 0xFF, 0xFF);
    return 0;
}

/* Empty function. */
void f2_func_0067AC40(void) {
}

/* Empty function. */
void func_0069DA20(void) {
}

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void f2_func_0067E570(Thing *t) {
    route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
}

/* Steps the actor's retry sequence. */
void f2_func_006A4680(Thing *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10C0));
}
