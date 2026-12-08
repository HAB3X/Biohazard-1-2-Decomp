// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* More File 2 versions of shared functions that differ from File 1 in shape: motion event schedules, action choices,
   the resource action block test, the room record pass and the child render work. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

/* A character as the opponent choice sees it, from 0xC00: the score table (20 bytes a row) and the row and column in use. */
typedef struct {
    u8 pad0[0xC00];
    s16 score[1];
    u8 padC02[0xC42 - 0xC02];
    u8 row;             /* 0xC42 */
    u8 col;             /* 0xC43 */
    u8 padC44[0xC54 - 0xC44];
    u8 reseed;          /* 0xC54 */
} ChooseView;

extern u8 D_00470090[0x6D40];
void func_0056AB70(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
s32 func_005F1230(Thing *t);
void func_005F0DD0(Thing *t);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void or_primary_animation_track_flags_82(Thing *t);
s32 func_005C5680(DrawObjFull *o, u8 what);
s32 return_disabled_resident_feature_query_zero_candidate(s32 id);
void func_00663560(void);
void choose_scene_slot_program_from_resource_type_and_room_variant_candidate(u8 i);
void func_005A8A90(void);
s32 flGetHierarchySI(const f32 *pos, s8 group);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void func_00620530(Obj250L *p);
void flmatCopy(Mat44 *dst, const Mat44 *src);
extern u8 func_00343030[];
u16 func_001ADEF0(s32 n);
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *o);
s32 serialize_actor_state_message_candidate(void *o, s32 kind);

/* Motion event schedule of a group of motions (0x65 to 0x68 and the others it lists): footsteps, sounds and effects at their frames. */
void dispatch_ce_nine_motion_indexed_surface_and_resource_frame_events_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(0x1A, o, 0, 0, speed);
        func_0056AB70(0x46, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        func_0056AB70(0x1A, o, 0, 0, speed);
        func_0056AB70(0x4E, o, 0, 0, speed);
        func_0056AB70(0x7E, o, 0, 0, speed);
        func_0056AB70(0xB1, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_0056AB70(0x16, o, 1, 0, speed);
        func_0056AB70(0x30, o, 1, 0, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(0x18, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        func_0056AB70(0x28, o, 0, 0, speed);
        func_0056AB70(0x3E, o, 0, 0, speed);
        break;
    case 0x12C:
        func_0056AB70(0xA, o, 0, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* Footstep schedule of the two motions 0x64A and 0x64B. */
void scenario1c_motion64a64b_kind0_audio_sequences_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0:
        break;
    case 0x64A:
        func_0056AB70(0x16, o, 0, 0, speed);
        func_0056AB70(0x27, o, 0, 0, speed);
        func_0056AB70(0x46, o, 0, 0, speed);
        break;
    case 0x64B:
        func_0056AB70(0x5D, o, 0, 0, speed);
        func_0056AB70(0x7F, o, 0, 0, speed);
        func_0056AB70(0xAC, o, 0, 0, speed);
        func_0056AB70(0xC5, o, 0, 0, speed);
        func_0056AB70(0xDC, o, 0, 0, speed);
        break;
    }
}

/* Picks the next action when the character has a target: an idle or roaming step while its score for the target is below 250, else a new target step. */
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t) {
    ChooseView *view = (ChooseView *)t;

    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005F0DD0(t);
        return;
    }
    if (view->row == 2) {
        if (view->score[view->row * 10] < 0xFA) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            return;
        }
    } else {
        if (((s16 *)((u8 *)view->score + view->row * 20))[view->col] < 0xFA) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            return;
        }
    }
    if (func_005F1230(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005F0DD0(t);
        view->reseed = 1;
    }
}

/* Switches the character to another motion, blending 10 frames from most states (none between the paired motions 0x10 and 0x11), or keeps ticking the current one. */
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1 && cur != 0x1A && cur != 0xD && cur != 0xC) {
            blend = 10.0f;
        } else if (cur == 0x10 && motion == 0x11) {
            blend = 0.0f;
        } else if (motion == 0x25) {
            blend = 10.0f;
        } else if (motion == 0x14) {
            or_primary_animation_track_flags_82(t);
            blend = 10.0f;
        } else if (cur == 0x25 || motion == 0x26) {
            or_primary_animation_track_flags_82(t);
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Tells whether the character cannot start the resource action `what` now: a busy status, a wrong action step, or a step that blocks it. */
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what) {
    s32 f = o->unkBA0;

    if (f & 0x1C0) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x20) {
        return 1;
    }
    if ((f & 0x8) && what != 2) {
        return 1;
    }
    if (o->act[1] == 0xBA) {
        return 1;
    }
    switch (what) {
    case 9:
        if (o->act[0] == 1 && o->act[1] == 0x98) {
            break;
        }
    case 1:
    case 3:
    case 6:
        if (func_005C5680(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (func_005C5680(o, what) != 0) {
            return 1;
        }
        if (o->unk174 == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Applies the saved model style to the player slots, starts each room record's program once it is pending and idle, and clears the interaction records. */
void apply_model_style_override_and_advance_interaction_records_candidate(void) {
    s32 i;
    u8 *records;
    u8 *pending;
    u8 *rec;
    u8 *state;

    records = D_00470090;
    if (FIELD(D_00470090, s32, 0x894) != -1) {
        for (i = 0; i < 0x80; i++) {
            *(s32 *)(records + i * 4 + 0x920) = FIELD(records, s32, 0x894);
        }
    }
    if (return_disabled_resident_feature_query_zero_candidate(0x64) != 0 && D_00306590.unk1A == 1 && D_00306590.unk1C == 0x19) {
        func_00663560();
    }
    for (i = 0; i < 0x10; i++) {
        rec = records + i * 0x60;
        if (*(pending = rec + 0x4F4B) != 0 && rec[0x4F43] == 0) {
            choose_scene_slot_program_from_resource_type_and_room_variant_candidate(i);
            *pending = 0;
            state = rec + 0x4F55;
            if (*state == 0x80 || *state == 0) {
                *(s16 *)(rec + 0x4F56) = 0x28;
            } else {
                *(s16 *)(rec + 0x4F56) = 0;
                *state = 0;
            }
        }
    }
    func_005A8A90();
    for (i = 0x1F; i >= 0; i--) {
        *(s16 *)(D_00470090 + i * 2 + 0x4F00) = 0;
    }
}

/* Re-reads which route node the character heads for, on start or when it arrives, and reports the change unless it is a partner. match: the partner byte and the route point stay raw offsets until the member names are known. */
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group) {
    s32 g;
    f32 dx;
    f32 dz;

    if (t->unkB9A != 0) {
        g = -1;
    } else {
        g = group;
    }
    if (restart == 0) {
        t->unkC9B = flGetHierarchySI(t->pos, g);
        t->unkC9A = t->unkC9B;
        t->unkC9B = Nav_NeighbourToward((u8 *)((s32)t + 0xC60), t->pos, t->unkC9A, 0, g, t->rot[1]);
        if (t->unkC9B != 0xFF && FIELD(t, u8, 0xBB4) != 1) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
    } else {
        dx = FIELD(t, f32, 0xC60) - t->pos[0];
        dz = FIELD(t, f32, 0xC68) - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            t->unkC9A = t->unkC9B;
            t->unkC9B = Nav_NeighbourToward((u8 *)((s32)t + 0xC60), t->pos, t->unkC9A, 0, g, t->rot[1]);
            if (t->unkC9B != 0xFF && FIELD(t, u8, 0xBB4) != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        }
    }
}

/* Creates a render work for a child effect with its own offset and an optional parent matrix; a resource without a track header is dropped again. */
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update) {
    void *def[2];
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(id)) != NULL) {
        select_render_work_resource_variant_candidate(p, id, variant);
        if ((u16)p->unk206 < 0xFF) {
            resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
            p->update = update;
            p->unk4 = 0;
            p->draw = func_00343030;
            *(Vec3 *)p->ofs = *(Vec3 *)ofs;
            p->mtx = NULL;
            if (m != NULL) {
                flmatCopy(&p->unk50, m);
                p->mtx = &p->unk50;
            }
            p->flags = flags | 0xA000;
            initialize_render_work_child_matrix_records_candidate(p, def[0], def[1], mask);
            return p;
        }
        func_00620530(p);
        p = NULL;
    }
    return p;
}

/* Sets the state bit for mode 1, 2 or 4 of the character's status; mode 2 also seeds its two random countdowns (halved in the second room variant) and starts the effect. match: default first keeps the compare chain's delay slots open; the countdown is one ternary. */
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 mode) {
    switch (mode) {
    default:
        return;
    case 1:
        o->unkBA0 |= 1;
        break;
    case 2:
        if (!(o->unkBA0 & 2)) {
            o->unkBA0 |= 2;
            o->unkC58 = D_00306590.unkC ? 0x1E : 0x3C;
            o->unkC5A = D_00306590.unkC ? ((u16)func_001ADEF0(1) % 0x19C8 + 0x960) / 2 : (u16)func_001ADEF0(1) % 0x19C8 + 0x960;
            construct_context_attached_type15_effect_with_random_counter_candidate(o);
            serialize_actor_state_message_candidate(o, 0xE);
        }
        break;
    case 4:
        o->unkBA0 |= 4;
        break;
    }
}
