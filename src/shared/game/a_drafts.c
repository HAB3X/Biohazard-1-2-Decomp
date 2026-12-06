/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"

typedef struct {
    u8 pad[0x24];
    s16 count;      /* 0x24 */
} SlotView;

extern s16 D_0023A7E8;
extern s16 D_0023A7EC;
extern u8 *D_003065F8[];
extern u8 D_006D7190[];
extern u8 D_003967D6[];
extern u8 D_006D5FC8[];

void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flvecApplyMat33(f32 *out, f32 *in, f32 *m);
void EvFlag_PutAsOurs(s32 id, s32 on);
void initialize_auxiliary_descriptor_route_request_timers_or_scenario_operation(void);
void initialize_compact_resource_record_route_request_timers_or_scenario_operation(void);
void *memcpy(void *dst, const void *src, u32 n);
void ItemSlot_SetItem(void *slot, s32 id);
void ItemSlot_UseUp(u8 slot);
s32 is_idle(void);
s32 count_active_type3200_instances_with_active_resource_records_candidate(void);


#ifdef NON_MATCHING   /* one instruction short: the original keeps the linked record test in the delay slot */
void restore_packet_response_serial_and_clear_primary_related_contact_identity_pairs_candidate(u8 *p) {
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

#ifdef NON_MATCHING   /* compare chain: the original tests 0, 2, 1 in that order, no case order tried gives it */
void initialize_scene_record_request_by_target_bank_kind_one_or_two(DrawObjFull *o) {
    switch (o->visible) {
    case 1:
        initialize_auxiliary_descriptor_route_request_timers_or_scenario_operation();
        break;
    case 2:
        initialize_compact_resource_record_route_request_timers_or_scenario_operation();
        break;
    case 0:
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* the original loads the alpha byte and the divisor in another order */
void fade_linked_sequence_rgba_until_hidden_terminal_state_four(DrawObjFull *o) {
    s32 step = (D_0023A7EC - D_0023A7E8) / 2;
    s32 per;
    u8 alpha;
    u8 next;

    alpha = FIELD(o, u8, 0xCCF);
    per = 0xFF / step;

    if (alpha < per) {
        o->visible = 0;
        o->act[0] = 4;
    } else {
        next = alpha - (u8)per;
        FIELD(o, u8, 0xCCF) = next;
        next = FIELD(o, u8, 0xCCF);
        FIELD(o, u8, 0xCCE) = next;
        FIELD(o, u8, 0xCCD) = next;
        FIELD(o, u8, 0xCCC) = next;
    }
}
#endif

#ifdef NON_MATCHING   /* one instruction short: the original keeps one more size term in a register */
void copy_packed_three_span_scene_parameter_data_and_rebase_views_candidate(s32 *src, s32 *view, u8 *buf) {
    s32 a = src[0];
    s32 b = src[1];
    s32 c = src[2];

    memcpy(buf, src + 3, a * 8 + b * 8 + c * 4);
    view[2] = (s32)buf;
    view[3] = view[2] + a * 8;
    view[4] = view[3] + b * 8;
}
#endif

#ifdef NON_MATCHING   /* the original reloads the timer from memory after the store */
s32 advance_record_work_timer_then_latch_class_selected_flag_and_clear_active_byte(u8 *owner, u8 *work) {
    (*(s16 *)(work + 0x14))++;
    if (work[8] * 30 < *(s16 *)(work + 0x14)) {
        EvFlag_PutAsOurs((s8)D_006D7190[owner[1]] + 0x32, 1);
        work[6] = 0;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* three instructions longer than the original */
s32 consume_type19a_quantity_to_replace_target_content_candidate(SlotView *rec, void *slot, s32 item) {
    switch (FIELD(rec, u16, 6)) {
    case 0x19A:
        if ((s16)item >= 0) {
            ItemSlot_SetItem(slot, item);
            rec->count--;
            if (rec->count > 0) {
                return 1;
            }
            ItemSlot_UseUp(FIELD(rec, u8, 2));
            return 2;
        }
        break;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* the original shares more of the return code */
s32 reject_room_1b_or_nonvariant_two_room20_in_mode_zero_candidate(u8 variant, u16 room) {
    if (!is_idle()) {
        return 0;
    }
    if (room == 0x1B) {
        return 1;
    }
    if (variant == 2) {
        return 0;
    }
    if (room == 0x20) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* a pct < 2 test: the original branches over a jump that carries the flag-word load in its delay slot */
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_six_hundred_candidate_005C8AB0(DrawObjFull *o) {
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
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_two_hundred_eight_hundred_candidate_005C8B70(DrawObjFull *o) {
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
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_four_hundred_eight_hundred_candidate_005C8C30(DrawObjFull *o) {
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

#ifdef NON_MATCHING   /* y and z: the original loads the rotated velocity before the position */
void add_rotated_local_velocity_to_pose_work_xyz(DrawObjFull *o) {
    f32 m[16];
    f32 v[3];

    flmatInit(m);
    func_00340310(o->unk90, o->unk92, o->unk94, m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xC0), m);
    o->unk38[0] = o->unk38[0] + v[0];
    o->unk38[1] += v[1];
    o->unk38[2] += v[2];
}
#endif

#ifdef NON_MATCHING   /* y and z: the original loads the rotated velocity before the position */
void rotate_local_cD8_displacement_by_actor_angles_and_contact_yaw_then_add_position(DrawObjFull *o) {
    f32 m[16];
    f32 v[3];

    flmatInit(m);
    func_00340310(o->unk90, FIELD(o, s16, 0xCE4), o->unk94, m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xCD8), m);
    o->unk38[0] = o->unk38[0] + v[0];
    o->unk38[1] += v[1];
    o->unk38[2] += v[2];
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

void collision_proxy_publish_grid_object_interaction_mode_one_candidate(GridProxy *p) {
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

#ifdef NON_MATCHING   /* declarations of the three drafts below */
#include "game.h"
#include "talkcond.h"
u16 func_001ADEF0(s32 n);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern u8 D_00386310[];
extern u8 D_006F75E0[4][8][8];
extern s8 D_006F7700[][8];
extern u8 D_0023BF7C;
extern DrawObjFull *D_0023BE04;
#endif

#ifdef NON_MATCHING   /* register order of the difficulty byte, row offset and table base (9 words differ) */
void draw_difficulty_bucket_value_into_explicit_owner_control_slot_candidate(u8 slot, u8 row) {
    u16 r = func_001ADEF0(1);

    D_00386310[slot] = D_006F75E0[D_0048BF60.unkBA & 3][row][r & 7];
}
#endif

#ifdef NON_MATCHING   /* the division's operand registers (v0/v1 swapped) and the order of the masks */
s16 draw_signed_byte_row_value_divide_clock_factor_and_replace_zero_candidate(u8 row) {
    s16 v = D_006F7700[row][func_001ADEF0(1) & 7] / D_0023BF7C;

    if (v == 0) {
        v = 1;
    }
    return v;
}
#endif

#ifdef NON_MATCHING   /* both returns branch to the shared exit; ours lays the second out inline (one word more) */
s32 func_005C7210(TalkCond *c) {
    DrawObjFull *p;

    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (FIELD(p, s8, 0) != 0 && p->unkBB4 == c->arg) {
            if (Char_IsOutOfGame(p, 0)) {
                return c->not == 1;
            }
            return c->not == 0;
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* float register numbering of the height and zero (3 words differ) */
extern s8 D_006D8190[];
extern u32 D_0048ADD0[];

s32 set_room_gated_effect_visibility_and_return_height_candidate(Thing *o) {
    f32 h = D_006D8190[D_00306590.unk1C];

    if (D_00306590.unk1A != 0x23 || (D_0048ADD0[0] & 0x40000) || h == 0.0f) {
        o->visible = 0;
        o->act[0] = 2;
        return 2;
    }
    o->visible = 1;
    o->act[0] = 1;
    return 1;
}
#endif

#ifdef NON_MATCHING   /* the second test is bnez; nop; b exit in the original (13 words differ) */
typedef struct Victim Victim;
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, Victim *p, u32 range, s32 a, f32 far);
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);

s32 test_related_actor_flag_admission_then_apply_request_8000_value_hundred(Thing *t) {
    void *target = t->target;

    if (target == NULL) {
        return 0;
    }
    if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
        return 0;
    }
    return (s8)test_and_apply_related_actor_interaction_admission_candidate(t, (Victim *)target, 0x8000, 0x15, 100.0f) != 0;
}
#endif

#ifdef NON_MATCHING   /* the style loop's registers (23 words differ) */
extern u8 *D_0070E2A4[];
extern u8 D_0023A820[2];

void rewrite_four_digit_resource_codes_and_selection_style_candidate(u8 *job) {
    u8 *base = D_0070E2A4[0];
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *rec = base + i * 6;
        u16 code;

        if (FIELD(job, s16, 0x12) == i) {
            rec[8] = 0x31;
        } else {
            rec[8] = 0x37;
        }
        code = ((D_0023A820[0] << 8) | D_0023A820[1]) + job[0x14 + i];
        rec[0xA] = code >> 8;
        rec[0xB] = code;
    }
}
#endif

#ifdef NON_MATCHING   /* the original keeps `id` in a2 across the call: its callee is static in the original's unit */
s8 *find_route_graph_node_list_by_signed_id_candidate(s8 from, s8 *tbl);
extern s8 *D_006D8EB0[];

s32 test_scene_route_node_edges_for_signed_byte_neighbor_candidate(s8 from, s8 id) {
    s8 *p = find_route_graph_node_list_by_signed_id_candidate(from, D_006D8EB0[D_00306590.unk1A]);

    if (p != NULL) {
        for (; p[0] != -1; p += 3) {
            if (p[1] == id) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* the F80 test is bnez; nop; b exit in the original (the open branch-over class; 15 words differ) */
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);

s32 allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->unkCE2 & 0x80) {
        if (FIELD(o, u32, 0xF80) & 0x440) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* the difference and its absolute value swap v0/a0 (15 words differ) */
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

#ifdef NON_MATCHING   /* register numbering of the loop bound, table and counter (21 words differ) */
extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;

u8 count_other_visual_state8_actors_sharing_room_object_id_candidate(DrawObjFull *o, s32 self) {
    u8 n = 0;
    u8 i;

    for (i = 0; i < D_0023BE14; i++) {
        if (FIELD(o, u8, 3) != self) {
            DrawObjFull *p = &D_00476DD0[i];

            if (p->unk54F == 8 && FIELD(p, u8, 0xCB0) == FIELD(o, u8, 0xCB0)) {
                n++;
            }
        }
    }
    return n;
}
#endif

#ifdef NON_MATCHING   /* the original loads the table first and tests the owner a second time at the end (34 vs 33 words) */
/* A resource record of D_003967D0 (0x3C bytes). */
typedef struct {
    s8 live;            /* 0x00 */
    u8 group;           /* 0x01 */
    u8 unk2[4];
    u16 content;        /* 0x06 */
    u8 unk8[0x18 - 8];
    u32 flags;          /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    u16 owner;          /* 0x28 */
    u8 unk2A[0x3C - 0x2A];
} ResourceRec;

extern ResourceRec D_003967D0[256];


u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(u8 group, u16 content) {
    s32 i;
    ResourceRec *r = D_003967D0;

    for (i = 0; i < 0x100; i++, r++) {
        if (r->live != 0 && r->owner == 0 && (r->flags & 1) && r->group == group && r->content == content) {
            return i;
        }
    }
    return 0;
}
#endif
