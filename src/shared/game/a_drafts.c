/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"

extern u8 *D_003065F8[];
extern u8 D_006D7190[];
extern u8 D_003967D6[];
extern u8 D_006D5FC8[];

void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flvecApplyMat33(f32 *out, f32 *in, f32 *m);
void EvFlag_PutAsOurs(s32 id, s32 on);
void initialize_auxiliary_descriptor_route(u8 *o);
void initialize_compact_resource_record_route(u8 *o);
void *memcpy(void *dst, const void *src, u32 n);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
void ItemSlot_UseUp(u8 slot);
s32 is_idle(void);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(void *o);
s32 count_active_type3200_instances(void);

/* Reads a value through a call so the original's load order comes out (see the match notes). */
static inline s32 S32Val(s32 v) { return v; }


#ifdef NON_MATCHING   /* one instruction short: the original keeps the linked record test in the delay slot */
/* Copies the response serial of a packet into the actor (and its linked partner) and clears four related bytes. */
void restore_packet_response_serial(u8 *p) {
    u8 *a = *(u8 **)(p + 8);
    u8 *b = NULL;
    u8 *linked = *(u8 **)(a + 0x28);

    if (linked != NULL) {
        b = a;
        a = linked;
    }
    a[0x116] = p[0x1B];
    a[0x117] = 0xFF;
    a[0x118] = 0xFF;
    a[0x119] = 0xFF;
    a[0x11A] = 0xFF;
    if (b != NULL) {
        b[0x116] = a[0x116];
        b[0x117] = 0xFF;
        b[0x118] = 0xFF;
        b[0x119] = 0xFF;
        b[0x11A] = 0xFF;
    }
}
#endif

/* Runs the setup for a scene record by its type. */
void initialize_scene_record_request(DrawObjFull *o) {
    switch (FIELD(o, u8, 1)) {
    case 1:
        initialize_auxiliary_descriptor_route((u8 *)o);
        break;
    case 2:
        initialize_compact_resource_record_route((u8 *)o);
        break;
    case 0:
        break;
    }
}

#ifdef NON_MATCHING   /* one instruction short: the original keeps one more size term in a register */
/* Copies a packed block of three spans into a buffer and points a view at the three spans. */
void copy_packed_three_span_scene_parameter(s32 *src, s32 *view, u8 *buf) {
    s32 a = src[0];
    s32 b = src[1];
    s32 c = src[2];

    memcpy(buf, src + 3, a * 8 + b * 8 + c * 4);
    view[2] = (s32)buf;
    view[3] = view[2] + a * 8;
    view[4] = view[3] + b * 8;
}
#endif

/* Counts a record's timer up and, once it passes its limit in seconds, sets the class's event flag and deactivates
   the record. */
s32 advance_record_work_timer_then_latch_class_selected_flag_and_clear_active_byte(u8 *owner, u8 *work) {
    (*(s16 *)(work + 0x14))++;
    if (*(s16 *)(work + 0x14) > work[8] * 30) {
        EvFlag_PutAsOurs((s8)D_006D7190[owner[1]] + 0x32, 1);
        work[6] = 0;
    }
    return 0;
}

/* Uses up one of a type 0x19A item, turning the target slot into the item given; returns 0, 1, or 2 when it was
   used up. */
s32 consume_type19a_quantity(ItemSlot *it, ItemSlot *target, s16 id) {
    s32 r = 0;

    if (it->unk6 != 0x19A) {
        return 0;
    }
    if (id >= 0) {
        ItemSlot_SetItem(target, id);
        it->unk24--;
        r = 1;
        if (it->unk24 <= 0) {
            ItemSlot_UseUp(it->index);
            r = 2;
        }
    }
    return r;
}

/* Returns 1 for rooms 0x1B, and 0x20 for variants other than 2, when the game is idle. */
s32 reject_room_1b_or_nonvariant_two_room20(u8 variant, u16 room) {
    if (!is_idle()) {
        return 0;
    }
    if (room == 0x1B) {
        return 1;
    }
    if (variant != 2) {
        if (room == 0x20) {
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING   /* a pct < 2 test: the original branches over a jump that carries the flag-word load in its delay slot */
/* Packs the actor's health band and a few flags into one code. */
s32 pack_actor_health_d14_and_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->unk544 / (f32)o->unk546);
    if (FIELD(o, u16, 0xD14) < 400) {
        code = 0x100;
    } else if (FIELD(o, u16, 0xD14) < 600) {
        code = 0x101;
    } else {
        code = 0x102;
    }
    if (pct >= 2) {
        if (pct < 20) {
            code += 3;
        } else if (pct < 50) {
            code += 6;
        } else {
            code += 9;
        }
    }
    if (o->unkBA0 & 1) {
        code |= 0x10;
    } else if (o->unkBA0 & 2) {
        code |= 0x20;
    }
    return code;
}
#endif

#ifdef NON_MATCHING   /* same pct < 2 branch layout as 005C8AB0 */
/* Packs the actor's health band and a few flags into one code (second variant). */
s32 pack_actor_health_d14_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->unk544 / (f32)o->unk546);
    if (FIELD(o, u16, 0xD14) < 200) {
        code = 0x200;
    } else if (FIELD(o, u16, 0xD14) < 800) {
        code = 0x201;
    } else {
        code = 0x202;
    }
    if (pct >= 2) {
        if (pct < 20) {
            code += 3;
        } else if (pct < 50) {
            code += 6;
        } else {
            code += 9;
        }
    }
    if (o->unkBA0 & 1) {
        code |= 0x10;
    } else if (o->unkBA0 & 2) {
        code |= 0x20;
    }
    return code;
}
#endif

#ifdef NON_MATCHING   /* same pct < 2 branch layout as 005C8AB0 */
/* Packs the actor's health band and a few flags into one code (third variant). */
s32 pack_actor_health_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->unk544 / (f32)o->unk546);
    if (FIELD(o, u16, 0xD14) < 400) {
        code = 0x300;
    } else if (FIELD(o, u16, 0xD14) < 800) {
        code = 0x301;
    } else {
        code = 0x302;
    }
    if (pct >= 2) {
        if (pct < 20) {
            code += 3;
        } else if (pct < 50) {
            code += 6;
        } else {
            code += 9;
        }
    }
    if (o->unkBA0 & 1) {
        code |= 0x10;
    } else if (o->unkBA0 & 2) {
        code |= 0x20;
    }
    return code;
}
#endif



#ifdef NON_MATCHING   /* the saved registers of the proxy and its owner are swapped (s0/s1) */
s32 test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(u8 n);

/* A grid object's owner (0xBA0: flags; 0xCB0: the mode it last published). */
typedef struct {
    u8 unk0[0xBA0];
    u32 flags;
    u8 unkBA4[0xC74 - 0xBA4];
    u8 unkC74;
    u8 unkC75;
    u8 unkC76;
    u8 unkC77[0xCB0 - 0xC77];
    u8 mode;
} GridOwner;

typedef struct {
    u8 unk0[0x34];
    GridOwner *owner;
    u8 unk38[0x44 - 0x38];
    u8 mode;            /* 0x44 */
    u8 flag;            /* 0x45 */
} GridProxy;

/* Passes a grid proxy's mode and flag on to its owner, unless the room's counter is full or the owner already has
   that mode. */
void collision_proxy_publish_grid_object(GridProxy *p) {
    GridOwner *owner = p->owner;

    if ((s8)test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(p->mode)) {
        if (owner->flags & 0x4000) {
            if (owner->mode == p->mode) {
                return;
            }
        }
        owner->unkC74 = 1;
        owner->unkC75 = 1;
        owner->unkC76 = p->flag;
        owner->mode = p->mode;
    }
}
#endif

#include "talkcond.h"
u16 func_001ADEF0(s32 n);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern s8 D_006F7700[][8];
extern u8 D_0023BF7C;
extern DrawObjFull *D_0023BE04;

#ifdef NON_MATCHING   /* the division's operand registers (v0/v1 swapped) and the order of the masks */
/* Returns a random entry of a row of a table divided by the frame rate factor, at least 1. */
s16 draw_signed_byte_row_value_divide_clock(u8 row) {
    s16 v = D_006F7700[row][func_001ADEF0(1) & 7] / D_0023BF7C;

    if (v == 0) {
        v = 1;
    }
    return v;
}
#endif

/* match: the second test reads c->not through an identity inline (S32Val): that gives the original's xor against zero and its two exits with filled delay slots. */
s32 func_005C7210(TalkCond *c) {
    DrawObjFull *p;

    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (p->active != 0 && p->unkBB4 == c->arg) {
            if (Char_IsOutOfGame(p, 0)) {
                return c->not == 1;
            }
            return S32Val(c->not) == 0;
        }
    }
    return 0;
}


typedef struct Victim Victim;
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, Victim *p, u32 range, s32 a, f32 far);
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);

/* match: three separate early returns, the last a plain 'return 1' after the apply call; that gives the original's branch over the second return. */
s32 test_related_actor_flag_admission_then_apply_request_8000_value_hundred(Thing *t) {
    void *target = t->target;

    if (target == NULL) {
        return 0;
    }
    if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
        return 0;
    }
    if ((s8)test_and_apply_related_actor_interaction_admission_candidate(t, (Victim *)target, 0x8000, 0x15, 100.0f)) {
        return 1;
    }
    return 0;
}


/* Tells whether the actor may break off its action: when idle in a zone, or when a control in mask 0x440 is
   pressed and its policy allows it. */
s32 allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(u8 *o) {
    if (o[2] == 0 && Char_CheckZonesAndIdle((DrawObjFull *)o) != 0) {
        return 1;
    }
    if ((o[0xCE2] & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF80) & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING   /* the difference and its absolute value swap v0/a0 (15 words differ) */
/* Returns the turn step from one angle toward another: one unit when close, the limit when far, 0 when equal. */
s16 choose_unit_turn_step_inside_signed_limit_or_limit_step_outside_candidate(s16 from, s16 to, s16 limit) {
    s16 d = to - from;
    s16 ad;

    if (d == 0) {
        return 0;
    }
    ad = d;
    if (ad < 0) {
        ad = -ad;
    }
    if (ad < limit) {
        if (d >= 0) {
            return 1;
        }
        return -1;
    }
    if (d < 0) {
        limit = -limit;
    }
    return limit;
}
#endif

