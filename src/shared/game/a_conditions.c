/* GAME.BIN: talk conditions (TalkCond_Check's kinds): each compares a value of the player p with the condition's val by
   the operation in c->not: 0 ==, 1 !=, 2 <, 3 >, 4 <=, 5 >= (or, for the polarity ones, a yes/no). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "talkcond.h"

extern DrawObjFull *D_0023BE04;     /* the NPCs in use */

s32 test_actor_inventory_resource_predicate_by_selector_candidate(DrawObjFull *p, s32 sel);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *p);
s32 pack_actor_health_d14_and_hundred(DrawObjFull *p);
s32 pack_actor_health_d14_hundred(DrawObjFull *p);
s32 pack_actor_health_hundred(DrawObjFull *p);
s32 test_byte_bank_flag_unbounded(u16 n);
extern u8 D_0023BE14;

/* Compares a halfword at 0xD14 of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_unsigned_d14(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, 0xD14) == c->val;
    case 1:
        return FIELD(p, u16, 0xD14) != c->val;
    case 2:
        return FIELD(p, u16, 0xD14) < c->val;
    case 3:
        return FIELD(p, u16, 0xD14) > c->val;
    case 4:
        return FIELD(p, u16, 0xD14) <= c->val;
    case 5:
        return FIELD(p, u16, 0xD14) >= c->val;
    default:
        return 0;
    }
}

/* Compares a halfword at 0xD16 of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_unsigned_d16(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, 0xD16) == c->val;
    case 1:
        return FIELD(p, u16, 0xD16) != c->val;
    case 2:
        return FIELD(p, u16, 0xD16) < c->val;
    case 3:
        return FIELD(p, u16, 0xD16) > c->val;
    case 4:
        return FIELD(p, u16, 0xD16) <= c->val;
    case 5:
        return FIELD(p, u16, 0xD16) >= c->val;
    default:
        return 0;
    }
}

/* Compares a halfword at 0xD30 of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_unsigned_d30(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, 0xD30) == c->val;
    case 1:
        return FIELD(p, u16, 0xD30) != c->val;
    case 2:
        return FIELD(p, u16, 0xD30) < c->val;
    case 3:
        return FIELD(p, u16, 0xD30) > c->val;
    case 4:
        return FIELD(p, u16, 0xD30) <= c->val;
    case 5:
        return FIELD(p, u16, 0xD30) >= c->val;
    default:
        return 0;
    }
}

/* Compares a word at 0xDCC of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_signed_dcc_word(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return p->unkDCC == c->val;
    case 1:
        return p->unkDCC != c->val;
    case 2:
        return p->unkDCC < c->val;
    case 3:
        return p->unkDCC > c->val;
    case 4:
        return p->unkDCC <= c->val;
    case 5:
        return p->unkDCC >= c->val;
    default:
        return 0;
    }
}

/* match: the field is read into a named local for == and != (the original's xor operand order); the index is added first (integer address arithmetic). */
s32 condition_compare_indexed_actor_d18(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u16 f = ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg];

        return f == c->val;
    }
    case 1: {
        u16 f = ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] < c->val;
    case 3:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] > c->val;
    case 4:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] <= c->val;
    case 5:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* match: the field is read into a named local for == and != (the original's xor operand order); the index is added first (integer address arithmetic). */
s32 condition_compare_indexed_actor_d34(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + 0xD34))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + 0xD34))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* match: the field is read into a named local for == and != (the original's xor operand order); the index is added first (integer address arithmetic). */
s32 condition_compare_indexed_actor_d54(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + 0xD54))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + 0xD54))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* match: the index is added first (integer address arithmetic), the field read into a named local for == and != */
s32 condition_compare_indexed_actor_fb0_byte(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u8 f = *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC));

        return f == c->val;
    }
    case 1: {
        u8 f = *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC));

        return f != c->val;
    }
    case 2:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) < c->val;
    case 3:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) > c->val;
    case 4:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) <= c->val;
    case 5:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) >= c->val;
    default:
        return 0;
    }
}

/* Compares the number of players with the condition's value, by the condition's operator. */
s32 condition_compare_global_byte_four_b_ae(TalkCond *c, DrawObjFull *p) {
    u8 v = D_0023BE14;

    switch (c->not) {
    case 0:
        return v == c->val;
    case 1:
        return v != c->val;
    case 2:
        return v < c->val;
    case 3:
        return v > c->val;
    case 4:
        return v <= c->val;
    case 5:
        return v >= c->val;
    default:
        return 0;
    }
}

/* Script condition: tests whether a byte of the actor equals the condition's value (or differs, when the condition
   is negated). */
s32 condition_compare_actor_d33_to_word(TalkCond *c, DrawObjFull *p) {
    if (FIELD(p, u8, VER(0xD33, 0xD37)) == c->val) {
        return c->not == 0;
    }
    return c->not == 1;
}

/* Script condition: tests whether a byte of the actor equals the condition's argument (or differs, when the
   condition is negated). */
s32 condition_compare_actor_d32_to_selector(TalkCond *c, DrawObjFull *p) {
    if (p->unkD32 == c->arg) {
        return c->not == 0;
    }
    return c->not == 1;
}

/* match: each predicate result is extended to s8 before it is or-ed into an s32 (the original's dsll32/dsra32 per call) */
s32 condition_compare_actor_packed_status(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* match: each predicate result is extended to s8 before it is or-ed into an s32 (the original's dsll32/dsra32 per call) */
s32 condition_compare_actor_packed_bit(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_d14_and_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* match: each predicate result is extended to s8 before it is or-ed into an s32 (the original's dsll32/dsra32 per call) */
s32 condition_compare_actor_bit(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_d14_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* match: each predicate result is extended to s8 before it is or-ed into an s32 (the original's dsll32/dsra32 per call) */
s32 condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* match: one exit through a result variable (the original has no copy of the epilogue in the branches) */
s32 condition_compare_inventory_selector(TalkCond *c, DrawObjFull *p) {
    s32 r;

    if (c->val == 0) {
        if (test_actor_inventory_resource_predicate_by_selector_candidate(p, (s8)c->arg) == 0) {
            r = c->not == 0;
        } else {
            r = c->not == 1;
        }
    } else {
        if (test_actor_inventory_resource_predicate_by_selector_candidate(p, (s8)c->arg) != 0) {
            r = c->not == 0;
        } else {
            r = c->not == 1;
        }
    }
    return r;
}

/* Tests a flag in the byte bank and compares it with the condition's value. */
s32 condition_compare_unbounded_byte_bank(TalkCond *c, DrawObjFull *p) {
    s32 on = 0;

    if (test_byte_bank_flag_unbounded(c->arg) == 1) {
        on = 1;
    }
    if (c->not == 0) {
        return on == c->val;
    }
    return on != c->val;
}

/* match: an if chain, not a switch (the original compares 0 first) */
s32 condition_compare_nonnegative_fixed(TalkCond *c, DrawObjFull *p) {
    s32 id;

    if (FIELD(p, s8, 0xDC7) >= 0) {
        return 0;
    }
    id = FIELD(p, s16, 0xDC2);
    if (id < 0) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == id;
    }
    if (c->not == 1) {
        return c->val != id;
    }
    return 0;
}

/* Same code as TalkCond_TalksToNpc: the NPC in use that has p's linked character number, compared with val. */
s32 condition_find_nonnegative_linked_target(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->unkDC7 < 0) {
        return 0;
    }
    m = p->unkDC2;
    if (m < 0) {
        return 0;
    }
    q = D_0023BE04;
    while (q != NULL) {
        /* (an inactive one in the list keeps it here, as in the original) */
        if (q->active != 0) {
            if (q->unkBB4 == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not== 0) {
        return c->val == q->unkBB4;
    }
    if (c->not== 1) {
        return c->val != q->unkBB4;
    }
    return 0;
}
