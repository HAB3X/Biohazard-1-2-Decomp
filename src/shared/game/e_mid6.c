/* GAME.BIN: state-hold and scaled-action routines shared by both games. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

#ifdef VERSION_F2
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif

/* The member of an actor that object.h does not name at the right place for both games: the head's turn angle. */
typedef struct {
    u8 pad0[VER(0xBD8, 0xBF4)];
    s16 headTurn;
} TurnView;

/* The members of an actor that object.h does not name yet: the scale at 0xC40, the animation set at 0xBA1 and the flags byte at 0x115. */
typedef struct {
    u8 pad0[0x115];
    u8 unk115;
    u8 pad116[VER(0xBA1, 0xBB9) - 0x116];
    u8 animSet;
    u8 padBA2[VER(0xC40, 0xC5C) - VER(0xBA2, 0xBBA)];
    f32 scale;
} ScaledView;

/* The members of an actor's model that object.h does not name yet: two bone matrices inside it. */
typedef struct {
    u8 pad0[0x82C];
    u8 *unk82C;
    u8 pad830[0x890 - 0x830];
    Mat44 *unk890;
} ModelBones;

extern f32 D_006F4DC8[][3];

void activate_actor_animation_track_banks(DrawObjFull *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void flmatScaleFactor33(Mat44 *m, f32 sx, f32 sy, f32 sz);
void prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(DrawObjFull *o, void *ptr);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *o);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *o, s32 motion);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(DrawObjFull *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
u8 tick_related_actor_blended_motion(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

/* Holds the motion chosen by the variant byte plus 3 until its animation ends or the actor turns away more than a quarter turn, then picks a new response to the target. */
void tick_variant_motion_hold(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, o->act[3] + 3);
        activate_actor_animation_track_banks(o);
        if (o->act[3] != 0) {
            o->act[2] = 2;
        }
        break;
    case 1:
        if (--o->unkE < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (((TurnView *)o)->headTurn > 0x4000 || ((TurnView *)o)->headTurn < -0x4000) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        }
        break;
    case 5:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 3);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* A scaled action aimed at the target: starts the motion, ticks it, and scales the target-facing bone by the actor's scale until the action reaches its final step. */
void tick_scaled_target_action(DrawObjFull *o) {
    ScaledView *v = (ScaledView *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;

    if (target == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(o, ((ModelBones *)target->model)->unk82C + 0x30);
        activate_actor_animation_track_banks(o);
        v->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 6, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, D_006F4DC8[v->animSet][0]) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, VER(0xD, 0xA));
            o->act[2] = 2;
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((ModelBones *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 2:
        if (tick_related_actor_blended_motion(o, D_006F4DC8[v->animSet][0]) > 0) {
            v->unk115 |= 1;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, VER(0xD, 0xA));
            o->act[2] = 2;
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((ModelBones *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 12:
    case 13:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(o);
        break;
    }
}
