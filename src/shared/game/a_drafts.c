/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "effect.h"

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
