/* GAME.BIN: functions the PC port hooks or reads, and other leftovers of the first half (run 13). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(ItemSlot *it, s32 id, s16 *out);
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s32 update_resource_quantity_cost_and_classify_use_result_candidate(ItemSlot *it, DrawObjFull *user);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void func_34B330(u16 id);
s32 apply_resource_health_status_effects_and_local_followups_candidate(ItemSlot *it, DrawObjFull *user);
s32 deploy_owned_type3201_when_live_type3200_count_below_eleven_candidate(ItemSlot *it, DrawObjFull *user);
s32 resource_effect_mask40_returns_zero(ItemSlot *it, DrawObjFull *user);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
char *get_resident_interaction_prompt_string_unchecked_candidate(s32 id);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void Char_Recover(DrawObjFull *o, s32 cond);
void record_local_owner_resource_effect_event_candidate(ItemSlot *it, s32 mode, DrawObjFull *p);
extern s16 D_006D62B8[];
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to);
f32 Player_GetVirusPercent(void);
void convert_actor_gauge_cap_percentage_to_integer_threshold_plus_five_candidate(DrawObjFull *o, f32 pct);
void func_34B7D0(s32 a, s32 b, s32 c);
extern u8 D_0048BF7D[];
extern u32 D_006E6C70[];
extern f32 D_00239DC8;
s32 func_005436F0(void *p);
extern Vec3 D_006D54A0;
extern u8 D_0030659C[];
extern f32 D_00239E18;

/* Action step 0 starts motion descriptor 0x64 on every track, later steps tick the tracks. */
void initialize_model_work_bank_motion64_then_advance_unit_step_candidate(DrawObjFull *o) {
    o->unk54A = 0x17;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u8, 0xBA5) = 0;
    FIELD(o, u32, 0xC94) |= 0x301;
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(o, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    default:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* The slot in o's inventory that goes with room item slot `slot` for a use of `kind` (1 or 0xC), 0xFF for none.
   @bug: mode is not set for any other kind. */
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind) {
    s16 extra;
    s16 type;
    s16 i;
    s32 mode;

    type = lookup_resource_compatibility_type_and_extra_halfword_candidate(&D_003967D0[(u8)slot], kind, &extra);
    if (type == 0) {
        return 0xFF;
    }
    switch ((s16)kind) {
    case 1:
        mode = 0;
        break;
    case 0xC:
        mode = 1;
        break;
    }
    i = select_actor_inventory_slot_by_type_and_positive_quantity_candidate(o, mode, type);
    if (i == 0xFF) {
        return 0xFF;
    }
    if ((s16)kind == 0xC) {
        if (D_003967D0[(u8)slot].unk24 >= D_003967D0[o->unkC84[i]].unk24) {
            return 0xFF;
        }
    }
    return i;
}

/* For an item slot in use with an owner: runs the cost update when its type has flag 1, takes one off the count when the
   update says 1, uses the slot up when the count has run out and the type has flag 0x40000. Returns 0, 1 (used), 2 (used
   up) or 3 (the update said 3). */
/* match: K&R parameters, so the u8 item reaches ItemSlot_UseUp unmasked. */
s8 func_00581A00(item, user)
u8 item;
DrawObjFull *user;
{
    u32 flags;
    s8 r;
    s8 res;
    ItemSlot *s;

    s = &D_003967D0[(u8)item];
    r = 0;
    res = 0;
    if (s->active == 0 || s->unk24 <= 0) {
        return 0;
    }
    if (s->owner != 0) {
        flags = ItemSlot_TypeInfo(s)->flags;
        if (flags & 1) {
            r = update_resource_quantity_cost_and_classify_use_result_candidate(s, user);
        }
        if (s->unk24 > 0 && r) {
            if (r == 1) {
                s->unk24--;
            }
            res = 1;
            if (s->unk24 <= 0 && (flags & 0x40000)) {
                ItemSlot_UseUp(item);
                res = 2;
            }
        }
        if (r == 3) {
            res = 3;
        }
    }
    return res;
}

/* As func_00581A00 for the item types with an effect (flags 4, 8 or 0x40 give the effect call; the result 4 counts as 2 used up),
   and a local actor hears the item sound (func_34B330) when anything happened. */
s8 apply_owned_resource_effect_by_exact_template_mask_candidate(item, user)
u8 item;
DrawObjFull *user;
{
    u32 flags;
    s8 r;
    s8 res;
    ItemSlot *s;

    s = &D_003967D0[(u8)item];
    r = 0;
    res = 0;
    if (s->active == 0 || s->unk24 <= 0) {
        return 0;
    }
    if (s->owner != 0) {
        flags = ItemSlot_TypeInfo(s)->flags;
        switch (flags & 0x4C) {
        case 4:
            r = apply_resource_health_status_effects_and_local_followups_candidate(s, user);
            break;
        case 8:
            r = deploy_owned_type3201_when_live_type3200_count_below_eleven_candidate(s, user);
            break;
        case 0x40:
            r = resource_effect_mask40_returns_zero(s, user);
            break;
        }
        if (s->unk24 > 0 && r) {
            if (r == 1) {
                s->unk24--;
            }
            res = 1;
            if (is_locally_controlled_actor_candidate(user) == 1) {
                func_34B330(s->unk6);
            }
            if (s->unk24 <= 0 && (flags & 0x40000)) {
                ItemSlot_UseUp(item);
                res = 2;
            }
        }
        if (r == 3) {
            res = 3;
        }
        if (r == 4) {
            res = 2;
        }
    }
    return res;
}

/* Applies the type's effect bits (ItemInfo.unkA[0]) to user: 1 heals (300 under status 8, else D_006D62B8[item id]), 2/4/8
   set a status flag, 0x10 and 0x20 act on its status bits 1 and 2; item 0x138 shows two prompts. Returns whether anything
   happened (0 when there is no user or its status has one of the bits 0x1E0). The mode switch recovers the character; the effect is then recorded.
   match: amount is s16, which is how the original merges the two sources. */
s32 apply_resource_health_status_effects_and_local_followups_candidate(ItemSlot *it, DrawObjFull *user) {
    u16 bits;
    s16 amount;
    s32 ret;
    s32 mode;
    s32 events;

    ret = 0;
    mode = 0;
    events = 0;
    if (user == NULL) {
        return 0;
    }
    if (user->unkBA0 & 0x1E0) {
        return 0;
    }
    bits = ItemSlot_TypeInfo(it)->unkA[0];
    if (user->unk546 > user->unk544) {
        if (bits & 1) {
            if (user->unkBA0 & 8) {
                amount = 300;
            } else {
                amount = D_006D62B8[it->unk6];
            }
            user->unk544 += amount;
            ret = 1;
            if (user->unk546 < user->unk544) {
                user->unk544 = user->unk546;
            }
            events |= 1;
        }
    }
    if (bits & 0xE) {
        if (bits & 2) {
            user->unkBA4 |= 0x20;
        } else if (bits & 4) {
            user->unkBA4 |= 8;
        } else if (bits & 8) {
            user->unkBA4 |= 0x10;
        }
        ret = 1;
        events |= 2;
    }
    if (bits & 0x10) {
        if (user->unkBA0 & 1) {
            mode |= 2;
            ret = 1;
            events |= 4;
        }
    }
    if (bits & 0x20) {
        if (user->unkBA0 & 2) {
            mode |= 4;
            ret = 1;
            events |= 8;
        }
    }
    if (it->unk6 == 0x138) {
        if (!(user->unkBA4 & 0x1000)) {
            user->unkBA4 |= 0x1000;
            ret = 1;
            if (is_locally_controlled_actor_candidate(user) == 1) {
                clear_gameplay_ui_owner_gate_and_close_candidate();
                request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(user, 6);
                create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, 0x50, 0x17C, 0x3C, 0x18, get_resident_interaction_prompt_string_unchecked_candidate(0x20));
                create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, 0x50, 0x198, 0x3C, 0x18, get_resident_interaction_prompt_string_unchecked_candidate(0x21));
            }
        }
    }
    if (ret != 0) {
        switch (mode) {
        case 1:
            Char_Recover(user, 1);
            break;
        case 2:
            Char_Recover(user, 2);
            break;
        case 4:
            Char_Recover(user, 3);
            break;
        case 7:
            Char_Recover(user, 4);
            break;
        case 6:
            Char_Recover(user, 5);
            break;
        case 3:
            Char_Recover(user, 6);
            break;
        case 5:
            Char_Recover(user, 7);
            break;
        case 8:
            Char_Recover(user, 8);
            break;
        case 0xF:
            Char_Recover(user, 9);
            break;
        }
        record_local_owner_resource_effect_event_candidate(it, events, user);
    }
    return ret;
}

/* Changes the progression gauge (unkBAC) of o by amount: mode 0 adds it, when none of unkBB6/BB8/BBA, status bit 0x400000
   or flag 0x1000 holds, and returns 1 when the gauge reached its cap D_006E6C70[unkB98] (flag 0x10000000 raised once, with
   a sound for the local player); mode 1 takes it off, down to 0. Only the active player (type 0, D_0048BF7D) takes part. */
s32 adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates(DrawObjFull *o, u16 amount, s8 mode) {
    u32 gauge;
    u32 limit;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF7D[0]) {
            return 0;
        }
        break;
    case 1:
        return 0;
    }
    switch (mode) {
    case 0:
        if (o->unkBB6 != 0 || o->unkBB8 != 0 || o->unkBBA != 0) {
            return 0;
        }
        if (o->unkBA4 & 0x1000) {
            return 0;
        }
        if (o->unkBA0 & 0x400000) {
            return 0;
        }
        gauge = o->unkBAC;
        notify_progression_gauge_threshold_crossings_candidate(o, gauge, gauge + amount);
        o->unkBAC += amount;
        if (!(Player_GetVirusPercent() < D_00239DC8)) {
            convert_actor_gauge_cap_percentage_to_integer_threshold_plus_five_candidate(o, 100.0f);
        }
        limit = D_006E6C70[o->unkB98];
        if ((u32)o->unkBAC >= limit) {
            o->unkBAC = limit;
            if (is_locally_controlled_actor_candidate(o) == 1) {
                if (!(o->unkBA4 & 0x10000000)) {
                    o->unkBA4 |= 0x10000000;
                    func_34B7D0(0x24, 0, 0);
                }
            }
            return 1;
        }
        return 0;
    case 1:
        gauge = o->unkBAC - amount;
        if ((s32)gauge <= 0) {
            o->unkBAC = 0;
        } else {
            o->unkBAC = gauge;
        }
        return 0;
    default:
        return 0;
    }
}

#ifdef NON_MATCHING /* two address sums (the model + kind * 4 + 0x820 and + 0x81C struct copies) add their operands in the other order (2 words) */
static inline u32 IdU32(u32 v) { return v; }
void task_copy_anchor_matrices_and_delay_offset_for_f6_motion_windows_candidate(DrawObjFull *o) {
    f32 scale = 1.0f;
    Vec3 v = D_006D54A0;
    DrawObjFull *owner = FIELD(o, DrawObjFull *, 0x28);
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    f32 frame;

    if (owner->unk1F2 != 0x15F && owner->unk1F2 != 0x160) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->unkC = D_0030659C[0] ? 8 : 0x10;
        FIELD(owner, u8, 0xF6) = 1;
        target = (DrawObjFull *)owner->unk24;
        o->unk24 = (s32)target;
    case 1:
        *(Mat44 *)*(Mat44 **)((s32)owner->model + (o->kind << 2) + 0x820) = **(Mat44 **)((s32)target->model + 0x870);
        frame = owner->unk1E4;
        if (owner->unk1F2 == 0x15F && frame < 16.0f) {
            if (frame < 10.0f) {
                o->act[0] = 0xFF;
                return;
            }
            if (frame <= 14.0f) {
                scale = 0.375f * (frame - 10.0f);
            } else {
                scale = 1.5f + -0.25f * (frame - 14.0f);
            }
        } else if (owner->unk1F2 == 0x160) {
            if (!(frame <= 28.0f)) {
                if (frame <= 30.0f) {
                    scale = 1.0f + 0.25f * (frame - 28.0f);
                } else if (frame <= 34.0f) {
                    scale = 1.5f + -0.375f * (frame - 30.0f);
                } else {
                    o->act[0] = 0xFF;
                    return;
                }
            }
        }
        if (scale != 1.0f) {
            flmatScale33(scale, *(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820));
        }
        if (--o->unkC < 0) {
            **(Mat44 **)((s32)owner->model + (o->kind << 2) + 0x81C) = **(Mat44 **)((s32)target->model + 0x870);
            flvecRotY(&v.x, D_00239E18 * (f32)(s32)(u16)target->unk92 / 65536.0f);
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[12] += v.x * target->unkB4[0];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[13] += v.y * target->unkB4[1];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[14] += v.z * target->unkB4[2];
        }
        if ((s8)owner->unkD32 != 0) {
            o->act[0] = 0xFF;
        }
        break;
    default:
        FIELD(owner, u8, 0xD32) = 1;
        FIELD(owner, u8, 0xF6) = 0;
        func_005436F0(o);
        break;
    }
}
#endif
