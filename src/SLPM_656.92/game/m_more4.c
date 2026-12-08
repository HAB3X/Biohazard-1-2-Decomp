/* GAME.BIN, File 2: action handlers and dispatchers between 0x5C0000 and 0x640000, part 14. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"

typedef struct SurfaceRec {
    s8 active; /* 0x00 */
    u8 pad1[0x2C - 1];
    s32 unk2C; /* 0x2C */
} SurfaceRec;


extern f32 D_006F4DC8[][3];
extern f32 D_249228;
extern u8 D_0023AC58;
extern u8 D_006DC128[];
extern u8 D_006DC170[];
extern u8 D_006DC188[];
extern u8 D_006DC190[];
extern u8 D_006DC198[];
extern u8 D_006DC1A0[];
extern u8 D_006DC1C8[];
extern u8 D_006DC3C0[];
extern u8 D_0071A05A[];
extern u8 D_24B1D0;

void Char_ClearStart(ActorD *a);
s16 Char_GetTurnSpeed(ActorD *a);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void Char_StartMotionRef(ActorD *a, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(ActorD *a);
void activate_actor_animation_track_banks(ActorD *a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 x, s32 y);
void create_actor_bound_callback_task();
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_006290E0(ActorD *a, s32 act, s32 step);
SurfaceRec *func_0063E290(ActorD *a);
s32 func_0063E440(SurfaceRec *rec, f32 *out);
s32 func_0063E600(SurfaceRec *rec, f32 *out);
s32 func_0063E650(SurfaceRec *rec, f32 *pos, f32 *out);
void or_primary_animation_track_flags_82(ActorD *a);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(ActorD *a);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(ActorD *a, s32 motion);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(ActorD *a, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);

/* Plays motion 0x22 with the actor's flags set, waits for the animation to end, then picks the health-dependent follow-up. */
void play_motion_22_then_pick_follow_up(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(a);
        }
        break;
    }
}

/* Glides the actor to a stored point over 20 steps with a motion, then restores the action bytes saved in the actor. */
void glide_actor_with_received_transform(ActorD *a) {
    s16 left;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 3);
            activate_actor_animation_track_banks(a);
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 1);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        left = a->unkCD4 - 1;
        a->unkCD4 = left;
        if (left <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)&a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Fades the hidden actor out over a second: its colour bytes scale down with the time left, and when the time is up it saves the state and marks its slot. */
void fade_out_hidden_actor(ActorD *a) {
    s16 left;
    s16 span;
    u8 slot;
    u8 fade;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        span = 60 / D_24B1D0;
        a->unkC = span;
        a->unkE = span;
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 5, 1);
            a->unkC48 = 2;
            slot = a->unkBB0;
            D_0071A05A[slot * 0x60] = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 2);
        } else {
            fade = a->unkE * 255 / a->unkC;
            a->unkCE6 = fade;
            a->unkCE5 = fade;
            a->unkCE4 = fade;
            a->unkCE7 = fade;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}

/* Hides the actor and sets its flags for a state that does nothing else. */
void hide_actor_with_flags(ActorD *a) {
    a->unk546 |= 0x1F;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    a->visible = 0;
}

/* Plays the motion reference of descriptor 0x2D6 with the actor flags set and binds a callback task, waits for the animation and then returns to the base action with motion
0x2050. */
void play_descriptor_2d6_with_task(ActorD *a) {
    a->unk546 |= 0x1F;
    a->unkBBC.word |= 0x40;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x2B;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC128, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        create_actor_bound_callback_task(a, a->unkABB, 3);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Turns the actor left or right by its turn speed in states 0x75 and 0x76 while it holds the motion reference of descriptor 0x2DE; switches to state 0x74 when the motion changes.
*/
void steer_by_state_75_76(ActorD *a) {
    a->unk546 |= 0x14;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[1]) {
    case 0x75:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    case 0x76:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x2D;
        a->unkD14 = 1;
        Char_ClearStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        if (a->unk520 != 0x2DE) {
            switch (a->act[1]) {
            case 0x75:
                Char_StartMotionRef(a, D_006DC188, 0.0f, 20.0f);
                break;
            case 0x76:
                Char_StartMotionRef(a, D_006DC188, 0.0f, 20.0f);
                break;
            }
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Turns the actor left or right by its turn speed in states 0x78 and 0x79 while it plays the motion reference of descriptor 0x2DE; switches to state 0x74 when the motion changes.
*/
void steer_states77_78_79(ActorD *a) {
    a->unk546 |= 0x14;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[1]) {
    case 0x77:
        break;
    case 0x78:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    case 0x79:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
    case 1:
        a->act[2]++;
        a->unk54B = 0x2E;
        a->unkD14 = 1;
        Char_ClearStart(a);
        if (a->unk520 != 0x2DE) {
            Char_StartMotionRef(a, D_006DC188, 0.0f, 20.0f);
            activate_actor_animation_track_banks(a);
        }
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Turns the actor right or left by its turn speed in states 0x7B and 0x7C while it plays the motion reference of descriptor 0x2DF; switches to state 0x74 when the motion changes.
*/
void steer_states7a_7b_7c(ActorD *a) {
    a->unk546 |= 0x14;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    case 0x7C:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
    case 1:
        a->act[2]++;
        a->unk54B = 0x2F;
        a->unkD14 = 1;
        Char_ClearStart(a);
        if (a->unk520 != 0x2DF) {
            Char_StartMotionRef(a, D_006DC190, 0.0f, 20.0f);
            activate_actor_animation_track_banks(a);
        }
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Plays the motion reference of descriptor 0x2DD, waits for the animation and switches to action 1 state 0x74. */
void play_descriptor_2dd_then_state_74(ActorD *a) {
    a->unk546 |= 0x14;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x2D;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC198, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[0] = 1;
            a->act[1] = 0x74;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
        }
        break;
    }
}

/* Plays the motion reference of descriptor 0x2E1, waits for the animation and then returns to the base action with motion 0x2050. */
void play_descriptor_2e1_then_return(ActorD *a) {
    a->unk546 |= 0x14;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x2D;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC1A0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Plays the motion reference of descriptor 0x2E3, then turns the actor half a circle and switches to action 1 state 0x74. */
void play_descriptor2e3_turn_half_circle(ActorD *a) {
    a->unk546 |= 0x14;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x2D;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC1C8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->rot[1] += 0x8000;
        Char_StartMotionRef(a, D_006DC170, 0.0f, 0.0f);
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        break;
    }
}

/* Plays visual 0x37 at the global animation speed: starts its motion reference, waits for the animation and then returns to the base action with motion 0x2050. */
void play_visual37_descriptorf6(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) {
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x37;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC3C0, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, D_249228) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
    case 0xFF:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Plays visual 0x42 at unit rate: starts its motion reference, waits for the animation and then returns to the base action with motion 0x2050. */
void play_visual_42_then_return(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) {
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x42;
        a->unkD14 = 1;
        Char_SaveStart(a);
    case 1:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        Char_StartMotionRef(a, &D_0023AC58, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* While the actor has a target, plays motion 0x12 with a contact descriptor, waits for the animation (timed from a table) and then responds to the target. */
void play_target_motion_then_respond(ActorD *a) {
    if (a->target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++;
            a->unk115 &= 0xFE;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x12);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0x17, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(a, D_006F4DC8[a->unkBB8.byte[1]][0]) > 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
            }
            break;
        }
    }
}

/* Plays reaction motion 0x21 and, when the animation ends, switches to action 4 step 0. */
void play_reaction_then_enter_action_4(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x21);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_006290E0(a, 4, 0);
        }
        break;
    }
}

/* Moves the actor by the offset that the surface record under it asks for, unless the actor is flagged or on a blocked step; returns whether it moved. */
s32 nudge_actor_by_surface_offset(ActorD *a) {
    SurfaceRec *rec;
    f32 delta[3];
    f32 *dy;
    f32 *dz;

    if ((a->unkBB8.word & 0x1000000) != 0) {
        return 0;
    }
    if ((a->unk546 & 1) != 0) {
        return 0;
    }
    rec = func_0063E290(a);
    if (rec == NULL) {
        return 0;
    }
    if (rec->active == 0) {
        return 0;
    }
    if (rec->unk2C == 0) {
        return 0;
    }
    delta[0] = 0.0f;
    dy = &delta[1];
    *dy = 0.0f;
    dz = &delta[2];
    *dz = 0.0f;
    if (func_0063E440(rec, delta) == 0) {
        if (func_0063E600(rec, delta) == 0) {
            a->pos[0] += delta[0];
            a->pos[1] += *dy;
            a->pos[2] += *dz;
            return 1;
        }
    }
    if (func_0063E650(rec, a->pos, delta) == 0) {
        a->pos[0] += delta[0];
        a->pos[1] += *dy;
        a->pos[2] += *dz;
        return 1;
    }
    return 0;
}
