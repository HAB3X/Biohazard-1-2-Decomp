/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/a_conditions.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
#include "talkcond.h"
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *p);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_six_hundred_candidate_005C8AB0(DrawObjFull *p);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_two_hundred_eight_hundred_candidate_005C8B70(DrawObjFull *p);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_eight_hundred_candidate_005C8C30(DrawObjFull *p);

s32 func_005CCFD0(TalkCond *c, DrawObjFull *p);
s32 func_005CD0C0(TalkCond *c, DrawObjFull *p);

/* match: the field is read into a named local for == and != (the original's xor operand order); the index is added first (integer address arithmetic). */
s32 func_005CCFD0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + 0xd38))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + 0xd38))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + 0xd38))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + 0xd38))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + 0xd38))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + 0xd38))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* match: the field is read into a named local for == and != (the original's xor operand order); the index is added first (integer address arithmetic). */
s32 func_005CD0C0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + 0xd58))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + 0xd58))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + 0xd58))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + 0xd58))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + 0xd58))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + 0xd58))[c->arg] >= c->val;
    default:
        return 0;
    }
}
