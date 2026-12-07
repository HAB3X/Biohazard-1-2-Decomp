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
typedef struct {
    u8 unk0[0x14];
    u8 *info;           /* 0x14: byte 0x16 is a mask of the contact kinds that do nothing */
    u8 unk18;
    u8 flags;           /* 0x19: 0x10 */
    u8 unk1A;
    u8 hit;             /* 0x1B: 0 none, 1 actor grid, 2 scene grid */
    f32 hitPos[3];      /* 0x1C */
    u8 unk28;           /* 0x28: counts the frames with a hit */
    u8 unk29[2];
    u8 hasLast;         /* 0x2B */
    u8 unk2C[4];
    f32 last[3];        /* 0x30: where the point was last time */
} ContactRec;
typedef struct {
    f32 v[3];           /* 0x00 */
    u16 radius;         /* 0x0C */
    u16 bone;           /* 0x0E: 0xFFFF the actor's own */
} SweepPoint;
typedef struct {
    u8 unk0[4];
    SweepPoint *pt;     /* 0x04 */
} SweepRef;
static inline s32 IdS32(s32 v) { return v; }
static inline f32 IdF32(f32 v) { return v; }
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s32 func_0054AB30(f32 r, ContactRec *rec, f32 *prev, f32 *cur);
s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, f32 *prev, f32 *cur, f32 *hit, f32 *nrm, u32 mask, s32 b, u32 *flags);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
void dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(ContactRec *rec, f32 *a, f32 *b, f32 *c, s32 kind);
extern u8 D_004747C1[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void *Char_Get(u8 type, u8 n);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
s32 func_00346C50(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
void Char_KnockDown(DrawObjFull *o);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_006D6ED0[];
extern f32 D_00239CDC;
extern f32 D_00239DD8;
extern u8 D_006DC4A8[];

typedef struct {
    u8 unk0[5];
    u8 pose;            /* 0x05 */
    u8 unk6[0x44 - 6];
} State8Row;

extern State8Row D_006E5940[];
extern s16 D_006F17C4[][16];
void select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(DrawObjFull *o, s32 a);
s32 tick_actor_directional_pose_four_track_combinations_candidate(DrawObjFull *o, f32 speed);
extern u8 D_006E5945[];
extern s16 D_006F17B2[][16];
void or_primary_animation_track_flags_82(DrawObjFull *o);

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

/* Each frame of the owner's motion 0x15F / 0x160 windows (the owner's byte 0xF6 is set while this task runs): copies the target's
   anchor matrix into the owner's model slot (0x820 + kind * 4), scales it over the window, and after the delay counter runs out
   copies it into the slot at 0x81C + kind * 4 with the target's yaw-turned offset added; ends (0xFF) when the window is over.
   match: IdU32 is an identity inline around the model pointers (the pointer joins the slot address after the index like the
   original); the matrix copies go through src and dst locals. */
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
        {
            Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
            Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820);

            *dst = *src;
        }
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
            {
                Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
                Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C);

                *dst = *src;
            }
            flvecRotY(&v.x, D_00239E18 * (f32)(s32)(u16)target->unk92 / 65536.0f);
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[12] += v.x * target->unkB4[0];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[13] += v.y * target->unkB4[1];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[14] += v.z * target->unkB4[2];
        }
        if (FIELD(owner, s8, VER(0xD32, 0xD4A)) != 0) {
            o->act[0] = 0xFF;
        }
        break;
    default:
        FIELD(owner, u8, VER(0xD32, 0xD4A)) = 1;
        FIELD(owner, u8, 0xF6) = 0;
        func_005436F0(o);
        break;
    }
}

/* Sweeps the point `ref` (on the actor's skeleton, or its own bone) from where the record last saw it to where it is now:
   against the actor grid (kind 1, twice with different masks) and then the scene grid (kind 2); a hit sets rec->hit and *hit, an
   actor of type 9 is told the hit position, normal and the scene hit kind 0x81. Returns 1 or 2 for the grid a-contact kinds that
   the caller reacts to, 0 otherwise.
   match: IdF32 around the first addend and IdS32 around the bone offset are identity inlines (load order, address sum order);
   found is tested with `& 0xFF`; the vector copies are struct assignments through casts. */
s32 query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(ContactRec *rec, DrawObjFull *a, SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == 2 && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, (f32 *)((u8 *)a + 0x50));
        cur.x += IdF32(a->unk38[0]);
        cur.y += a->unk38[1];
        cur.z += a->unk38[2];
    } else {
        m = *(f32 **)((s32)a->model + IdS32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += IdF32(m[12]);
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (func_0054AB30((f32)(u32)p->radius, rec, &prev.x, &cur.x) == 0) {
        if (rec->flags & 0x10) {
            found = 0;
            if (!(rec->info[0x16] & 8)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x24002, 0, &flags) == 1) {
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (D_004747C1[*out * 0x60] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            if (!(found & 0xFF)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, &flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0) {
            if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&prev.x, &cur.x, pa, pb, 0, 0, &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        FIELD(a, u8, 0x188) = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            if (!(rec->info[0x16] & (1 << rec->hit))) {
                dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(rec, pa, nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->unk28++;
    }
    return ret;
}

void tick_related_actor_facing_motion_then_inverse_quarter_turn_response_candidate(DrawObjFull *o) {
    u8 *p;
    s16 d;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            d = func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((f32)(s16)(d - o->unk92)) < 16384.0f) {
                idx = FIELD(o, u8, 0xB99) * 2;
                o->unk92 = d;
                o->act[3] = 0;
            } else {
                idx = FIELD(o, u8, 0xB99) * 2 + 1;
                o->unk92 = d + 0x8000;
                o->act[3] = 1;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6ED0 + idx * 8);
            request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        FIELD(o, u8, 0x32) = D_0030659C[0] ? 0x1E : 0x3C;
        if (o->act[3] == 0) {
            o->unk92 -= 0x4000;
            flmatRotY33(D_00239CDC, (f32 *)(FIELD(o->model, u32, 0x824) + 0x40));
        } else {
            o->unk92 += 0x4000;
            flmatRotY33(D_00239DD8, (f32 *)(FIELD(o->model, u32, 0x824) + 0x40));
        }
        Char_KnockDown(o);
        break;
    }
}

/* Action two, step 8: the resource's directional return. Step 0 and 1 start the pose motion (or the resource pair), step 2 waits for it and
   goes on to step 7 (or 1 for the local player or an NPC of type 1). */
void actor_action_two_state8_directional_resource_return_candidate(DrawObjFull *o) {
    s32 pose = D_006E5940[(u16)o->unkCA8].pose;
    s16 *row;
    s32 k;
    s32 flags = *(s32 *)&D_006E5940[(u16)o->unkCA8];

    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x80;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        if (flags & 2) {
            select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
        } else {
            Char_StartMotion(o, ((s16 *)D_006F17C4[(u16)pose])[FIELD(o, u8, 0xBCD)], 0.0f, 4.0f);
        }
        break;
    case 2:
        if (flags & 2) {
            if ((u8)tick_actor_directional_pose_four_track_combinations_candidate(o, o->unkBA8) > 0) {
                if (o->kind == D_0048BF7D[0] || o->type == 1) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    return;
                }
                o->act[0] = 2;
                o->act[1] = 7;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return;
            }
        } else if ((s8)tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            if (o->kind == D_0048BF7D[0] || o->type == 1) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return;
            }
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* Action two, step 9: the same with the pose table D_006F17B2 and a second check of flag 8 of unk1F1. */
void actor_action_two_state9_directional_pose_transition_candidate(DrawObjFull *o) {
    s32 pose = D_006E5945[(u16)o->unkCA8 * 0x44];

    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x80;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, ((s16 *)D_006F17B2[(u16)pose])[FIELD(o, u8, 0xBCD)], 0.0f, 14.0f);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            if (o->kind == D_0048BF7D[0] || o->type == 1) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->act[0] = 2;
                o->act[1] = 7;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        }
        if (!(FIELD(o, s8, 0x1F1) & 8)) {
            if (o->kind == D_0048BF7D[0] || o->type == 1) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return;
            }
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* Action two, steps 0xF and 0x10: plays D_006DC4A8, then waits for the event byte 0x116 and plays 0x3089 before going back to idle.
   match: the byte 0x116 is read through FIELD and cleared through an integer address (one address register otherwise). */
void actor_action_two_states0f_10_event_followup_descriptor_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x80;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        FIELD(o, u8, 0xD32) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        if (FIELD(o, u8, 0x116) != 0) {
            (*(u8 *)((s32)o + 0x116)) = 0;
            FIELD(o, u8, 0x115) |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x3089, 0.0f, 10.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Sends the item record's type to the actor command that handles it: 0x193 to the b6 snapshot, 0x3201 to the b8 one; returns 1 for those two.
   match: the two commands are declared with the item index as a second argument, which the original's caller leaves in a1. */
void set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(DrawObjFull *o, u8 id);
void set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(DrawObjFull *o, u8 id);

s32 route_two_item_record_types_to_b6_or_b8_actor_command_candidate(DrawObjFull *o, u8 id) {
    switch (D_003967D0[id].unk6) {
    case 0x193:
        set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(o, id);
        break;
    case 0x3201:
        set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(o, id);
        break;
    default:
        return 0;
    }
    return 1;
}

/* Ticks a delayed resource instance's counter (the byte at 1 is cleared first); when it reaches exactly 0 and the item slot it names is
   active, a slot of this room (D_003065AC) without an owner gets its object made (and, if the pending flag 0x200000 was set, its area),
   any other slot just loses the flag.
   match: the NULL test and the active test are one `||` condition (the original's branch over a return). */
extern u16 D_003065AC[];
void *ItemSlot_MakeObj(ItemSlot *e);
void ItemSlot_MakeArea(ItemSlot *e);

void activate_delayed_resource_instance_only_at_exact_zero_counter_candidate(void *o) {
    ItemSlot *s;
    s32 n;

    FIELD(o, u8, 1) = 0;
    n = FIELD(o, s16, 0x10) - 1;
    FIELD(o, s16, 0x10) = n;
    if ((s16)n == 0) {
        s = &D_003967D0[FIELD(o, u8, 0x240)];
        if (s == NULL || s->active == 0) {
            return;
        }
        if (D_003065AC[0] == (u8)s->unk1 && s->owner == 0) {
            ItemSlot_MakeObj(s);
            if (s->flags & 0x200000) {
                s->flags &= ~0x200000;
                if (s->owner == 0) {
                    ItemSlot_MakeArea(s);
                }
            }
        } else {
            s->flags &= ~0x200000;
        }
    }
}

/* Adds the actor's local velocity (0xC0), turned by its three angles (0x90 to 0x94), to its position. */
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void flmatInit(f32 *m);

/* match: IdF32 around the y and z velocity loads it before the position, like the original. */
void add_rotated_local_velocity_to_pose_work_xyz(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    func_00340310(FIELD(o, s16, 0x90), FIELD(o, s16, 0x92), FIELD(o, s16, 0x94), &m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xC0), (f32 *)&m);
    o->unk38[0] = o->unk38[0] + v[0];
    o->unk38[1] += IdF32(v[1]);
    o->unk38[2] += IdF32(v[2]);
}

/* The model node pointer of scene entity idx: from the scene pool D_00360104 (flag set) or from the model of the entity in D_0036010C
   (0x8C bytes each), node at 0x820 + node * 4. */
extern s32 D_00360104[];
extern u8 D_0036010C[];

void *get_scene_entity_model_node_candidate(s32 idx, s32 node, s32 flag) {
    if (flag) {
        idx = idx * 0x11A0;
        return *(void **)(*(s32 *)(D_00360104[0] + idx + 0x70) + node * 4);
    }
    return *(void **)(*(s32 *)(*(s32 *)(D_0036010C + idx * 140) + 0x34) + node * 4 + 0x820);
}

#ifdef NON_MATCHING /* 4 words (2 with ItemSlot_PutAway(s32 i), which clashes with the u8 prototype here): the masked slot and the loaded field swap v0/v1 in the compare */
s32 admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(DrawObjFull *o, s32 slot);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, s32 b);

s32 admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(DrawObjFull *o, s32 slot) {
    if (D_003967D0[(u8)slot].active == 0) {
        return 1;
    }
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 6)) {
        return 1;
    }
    o->unkC7F = slot;
    if ((u8)slot == o->unkC7C) {
        ItemSlot_PutAway(slot);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    o->unk54F = 0x15;
    o->act[0] = 1;
    o->act[1] = 0x24;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, slot);
    return 0;
}
#endif

#ifdef NON_MATCHING /* 8 words: the original builds the two row addresses in other registers (a0/v1 swapped) and starts the loop counter with `andi s5,zero,0xFF` */
extern u16 D_006F1730[];
extern u16 D_006F1770[];
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 id);
u16 func_001ADEF0(s32 a);
void *memset(void *p, s32 c, u32 n);

u16 select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class(DrawObjFull *o, u8 dir) {
    u16 cand[4];
    u8 cls;
    u8 i;
    u8 n;
    u16 *ids;
    u16 *motions;
    u8 cnt;

    if (o->act[1] == 0x40) {
        cls = 3;
    } else {
        cls = FIELD(o, u8, 0x140);
        if (FIELD(o, u8, 0x143) & 1) {
            return 0x1049;
        }
    }
    memset(cand, 0, 8);
    n = 0;
    ids = (u16 *)((s32)D_006F1730 + (cls << 3) + (dir << 5));
    i = 0;
    motions = (u16 *)((s32)D_006F1770 + (cls << 3) + (dir << 5));
    for (; (u8)i < 4; i++) {
        if (ids[i] != 0 && lookup_actor_current_descriptor_motion_variant_entry_candidate(o, ids[i]) != 0 && FIELD(o, u16, 0xC32) != motions[i]) {
            cand[n++] = motions[i];
        }
    }
    cnt = n;
    if (cnt == 0) {
        return FIELD(o, u16, 0xC32);
    }
    return cand[func_001ADEF0(1) % cnt];
}
#endif

#ifdef NON_MATCHING /* 3 words: the final sum builds slot * 20 in the other register */
typedef struct {
    u8 key1;
    u8 key2;
    u16 unk2;
    u16 offset;
    u16 unk6;
} RecordRow;

extern RecordRow *D_0030663C[];

u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot) {
    RecordRow *row;

    for (row = D_0030663C[0]; row->key1 != 0xFF; row++) {
        if (row->key1 == a && row->key2 == b) {
            return (u8 *)D_0030663C[0] + row->offset + slot * 20;
        }
    }
    return NULL;
}

#endif
