/* GAME.BIN: variant E actor routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"

/* The members of a variant E actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[VER(0xBE8, 0xBFC) - 0x14];
    u8 unkBE8;
    u8 unkBE9;
    u8 padBEA[VER(0xC36, 0xC54) - VER(0xBEA, 0xBFE)];
    u8 unkC36;
} VariantEView;

s8 Thing_Notices(DrawObjFull *o, DrawObjFull *other, u32 range, s32 a, f32 far);
void initialize_variant_e_transition_counters_candidate(DrawObjFull *o);
u16 func_001ADEF0(s32 n);
typedef struct {
    u8 pad0[VER(0xD2E, 0xD46)];
    s16 unkD2E;
} IdleCountView;

void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(DrawObjFull *o, s32 motion, f32 start);
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(DrawObjFull *o);
typedef struct {
    u8 pad0[VER(0xB1F, 0xB37)];
    u8 unkB1F;
} FamilyView;

void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(DrawObjFull *o, s32 motion, f32 start);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(DrawObjFull *o);
s32 func_005E43C0(DrawObjFull *o);
void func_005E3AF0(DrawObjFull *o, s32 a);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(DrawObjFull *o, s32 motion);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void func_005B4600(DrawObjFull *o, s32 motion, f32 start);
void set_variant_e_action_and_initialize_transition_candidate(DrawObjFull *o, s32 act, s32 step);

/* Sets the two flags that tell whether the actor is far from or close to its target, by its motion and the distance. */
void set_variant_e_flags(DrawObjFull *o) {
    switch (o->unk1F2) {
    case 0x96:
        if (o->unk1E4 < 10.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (o->unk1E4 < 1.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        o->unkF4[0] = 0;
        o->unkF4[1] = 1;
        break;
    default:
        o->unkF4[0] = 1;
        o->unkF4[1] = 0;
        break;
    }
}

/* Moves the actor by its root's local motion, rotated by its heading and scaled. */
void apply_root_translation(DrawObjFull *o) {
    Mat44 rot;
    Mat44 scale;
    f32 move[3];

    flmatInit((f32 *)&rot);
    func_00340310(0, o->unk92, 0, (f32 *)&rot);
    if (!(o->unk54A & 8)) {
        flmatMakeScale(o->unkB4[0], 1.0f, o->unkB4[2], (f32 *)&scale);
        flmatMul2((f32 *)&rot, (f32 *)&scale);
    }
    o->unk54A &= 0xFFF7;
    flvecApplyMat33(move, (f32 *)o->unk4E4, (f32 *)&rot);
    move[0] *= o->unkF0;
    move[1] *= o->unkF0;
    move[2] *= o->unkF0;
    o->unk38[0] += move[0];
    o->unk38[1] += move[1];
    o->unk38[2] += move[2];
}

/* Stands and aims its pose at the target; when the wait ends or the timer runs out it chooses the next target action. */
void tick_standing_aim(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 0);
        activate_actor_animation_track_banks(o);
        func_005E3AF0(o, 0);
        break;
    case 1:
        if (o->unkC != 0) {
            if (--o->unkC <= 0) {
                o->unkC = 0;
            }
        } else if (func_005E43C0(o)) {
            func_005E3AF0(o, 0);
            break;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_005E3AF0(o, 1);
        if (--o->unkE <= 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(o);
        }
        break;
    }
}

/* Plays motions 0x18, 0x14 and 0x16 one after another, then 7 from frame 20, and hands over to action 1 step 8. */
void tick_motion_chain(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B4600(o, 0x18, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B4600(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B4600(o, 0x16, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_005B4600(o, 7, 20.0f);
            activate_actor_animation_track_banks(o);
            set_variant_e_action_and_initialize_transition_candidate(o, 1, 8);
        }
        break;
    }
}

/* Chooses the action against the current target: idle step, a wait, or an attack step picked at random. */
void choose_variant_e_action(DrawObjFull *o) {
    VariantEView *v = (VariantEView *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;

    if (target != NULL) {
        v->unkBE8 = o->act[0];
        v->unkBE9 = o->act[1];
        o->act[2] = 0;
        o->act[3] = 0;
        if (v->unk12 != 0) {
            o->act[0] = 1;
            o->act[1] = 0xA;
        } else if ((target->unkBA0 & 0x2000178) || target->act[0] == 5) {
            o->act[0] = 1;
            o->act[1] = 8;
        } else if (!Thing_Notices(o, target, 0x10000, 10, 800.0f)) {
            o->act[0] = 1;
            o->act[1] = 8;
        } else if ((func_001ADEF0(1) & 0xF) < 10) {
            o->act[0] = 2;
            o->act[1] = 0;
        } else {
            o->act[0] = 2;
            o->act[1] = 1;
        }
        initialize_variant_e_transition_counters_candidate(o);
        v->unkC36 = 1;
    }
}

/* Counts its calls, waits in idle, and reselects the attack, approach or wait policy when the timer ends. */
void tick_idle_wait(DrawObjFull *o) {
    ((IdleCountView *)o)->unkD2E++;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (--o->unkE < 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xA:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0xB, 0.0f);
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0;
        }
        break;
    }
}

/* Plays one of four response motions chosen by two flags, then picks the next state when the tracks finish. */
void tick_four_way_response(DrawObjFull *o) {
    FamilyView *v = (FamilyView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk188 != 0) {
            if (v->unkB1F == 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x23, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x24, 0.0f);
            }
        } else {
            if (v->unkB1F == 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x21, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x22, 0.0f);
            }
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(o);
        }
        break;
    }
}
