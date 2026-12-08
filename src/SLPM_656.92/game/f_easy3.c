#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 padC44[0xC44];
    f32 doorPos[3]; /* 0xC44 */
    u8 padC50[0xC5C - 0xC50];
    s16 doorTurn; /* 0xC5C */
} ActorDoorF2;

typedef struct {
    s16 motion; /* 0x00 */
    s16 motionB; /* 0x02 */
    u8 pad4[0x1C];
} StanceRow;

extern u8 D_0071A075[];
extern u8 D_24B1D0;
extern ActorF2 *D_24AFAC;
extern f32 D_2492E0;
extern Vec3 D_00726A48;
extern Vec3 D_00726AA0;
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern StanceRow D_00732860[];
extern u8 D_00726F95[];
extern u8 D_007200A0[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
u16 func_001ADEF0(s32 n);
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 bank, s32 id);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void or_primary_animation_track_flags_82(ActorF2 *a);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
void Char_StartMotion(ActorF2 *a, s32 id, f32 start, f32 blend);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate();
/* match: no prototype, the callers pass two or three of its arguments. */
void serialize_actor_state_message_candidate();
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 animation_event_crosses_frame_candidate_00543460(ActorF2 *o, s32 layer, f32 frame, f32 speed);
u8 func_00550F10(s32 which, ActorF2 *o);
s32 Char_StepToDoorSpot(ActorF2 *o, u8 how);
f32 Char_GetMotionLoopFrame(ActorF2 *o, s32 id, u16 which);
s16 Char_GetTurnSpeed(ActorF2 *o);
s32 Thing_GetTargetAngle(ActorF2 *t, ActorF2 *target);

/* Action handler: puts the actor beside its target and, by the target's byte at 0xB36, starts the next step (5: action 3 step 5; 3: motion 0x28 and a turn toward the target; 4 or 6: motion 0x20); otherwise it runs the animation and counts the timer down to start the motion 0x20, 0x1E or 0x1F. */
void f2_func_0067A010(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726AA0;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unk10 = 0x8A;
        a->unkE = 0;
    } else if (a->unkB36 == 3) {
        a->act[2]++;
        func_00678E60(a, 0x28, 0);
        a->rot[1] = a->rot[1] + (s16)Thing_GetTargetAngle(a, target);
    } else if (a->unkB36 == 4 || a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x20, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[2] = 6;
            target->unkB36 = 0x63;
            func_00678E60(a, 0x20, 0);
        } else if (a->unkE & 1) {
            func_00678E60(a, 0x1E, 0);
        } else {
            func_00678E60(a, 0x1F, 0);
        }
    }
}

/* Action handler: step 0 enters the state 0x1A and falls into step 1, which starts motion 0x205D with a blend of 0 or 6 and activates the track banks; step 2 waits for the animation and step 3 runs func_00550F10 (0): when it is 1 it ticks again and returns to step 2, otherwise it restarts the action 1 step 0x34. */
void func_00641A80(ActorF2 *a) {
    a->unk546 |= 0xF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x205D, 0.0f, a->unk520 == 0x205C ? 0.0f : 6.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) > 0) {
            a->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(0, a)) {
        case 0:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(a, a->unkBC0);
            a->act[2] = 2;
            break;
        default:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        }
        break;
    }
}

/* Action handler: the same steps as func_00641A80 with motion 0x205E and func_00550F10 asked with 1. */
void func_00641C10(ActorF2 *a) {
    a->unk546 |= 0xF;
    a->unk54F = 0;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x205E, 0.0f, a->unk520 == 0x205C ? 0.0f : 6.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) > 0) {
            a->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(1, a)) {
        case 0:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(a, a->unkBC0);
            a->act[2] = 2;
            break;
        default:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            break;
        }
        break;
    }
}

/* Action handler for approaching a door: step 0 remembers the door position and turn from the actor's members and starts stepping to the door spot; later steps keep stepping until the spot is reached, then start motion 0x1016, wait for it and restart action 1 step 0x4A. */
void func_0064C1B0(ActorF2 *a) {
    a->unk546 |= 0x17;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x21;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        ((ActorDoorF2 *)a)->doorPos[0] = a->unkABC[0];
        ((ActorDoorF2 *)a)->doorPos[2] = a->unkABC[2];
        ((ActorDoorF2 *)a)->doorPos[1] = a->pos[1];
        ((ActorDoorF2 *)a)->doorTurn = a->unkAC8;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1016, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        break;
    }
}

/* Action handler: on a motion change it restarts the action at step 1 (motion 0x2050 when the change is 2), otherwise step 0 enters state 0x80 and step 0x32 starts the motion of the table row for the kind read at 0xCB8, keeping the actor still for the listed kinds; step 0x33 turns the actor left each frame. */
void func_0064F230(ActorF2 *a) {
    s32 kind;

    kind = D_00726F95[((ActorAltF2 *)a)->unkCB8 * 0x44];
    switch (Char_TakeMotionChange(a) & 0xFF) {
    case 1:
        a->act[2] = 0;
        break;
    case 2:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(a);
        serialize_actor_state_message_candidate(a, 1);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2] = 0x32;
        a->unk54B = 0x80;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unkBE0 = 0;
        ((ActorAltF2 *)a)->unkBE5 = 1;
    case 0x32:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        switch ((u16)kind) {
        case 1:
        case 0:
        case 6:
        case 9:
            Char_StartMotion(a, D_00732860[(u16)kind].motion, Char_GetMotionLoopFrame(a, (u16)D_00732860[(u16)kind].motion, 0), 10.0f);
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            break;
        default:
            Char_StartMotion(a, D_00732860[(u16)kind].motion, 0.0f, 10.0f);
            break;
        }
        activate_actor_animation_track_banks(a);
        break;
    case 0x33:
        a->rot[1] -= Char_GetTurnSpeed(a);
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        switch ((u16)kind) {
        case 1:
        case 0:
        case 6:
        case 9:
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            break;
        }
        break;
    }
}

/* Action handler: the same steps as func_0064F230 with the steps 0x3C and 0x3D, the second motion column of the table and the turn to the right. */
void func_0064F480(ActorF2 *a) {
    s32 kind;

    kind = D_00726F95[((ActorAltF2 *)a)->unkCB8 * 0x44];
    switch (Char_TakeMotionChange(a) & 0xFF) {
    case 1:
        a->act[2] = 0;
        break;
    case 2:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(a);
        serialize_actor_state_message_candidate(a, 1);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2] = 0x3C;
        a->unk54B = 0x80;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unkBE0 = 0;
        ((ActorAltF2 *)a)->unkBE5 = 1;
    case 0x3C:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        switch ((u16)kind) {
        case 1:
        case 0:
        case 6:
        case 9:
            Char_StartMotion(a, D_00732860[(u16)kind].motionB, Char_GetMotionLoopFrame(a, (u16)D_00732860[(u16)kind].motionB, 0), 10.0f);
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            break;
        default:
            Char_StartMotion(a, D_00732860[(u16)kind].motionB, 0.0f, 10.0f);
            break;
        }
        activate_actor_animation_track_banks(a);
        break;
    case 0x3D:
        a->rot[1] += Char_GetTurnSpeed(a);
        tick_actor_animation_tracks_candidate(a, a->unkBC0);
        switch ((u16)kind) {
        case 1:
        case 0:
        case 6:
        case 9:
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            break;
        }
        break;
    }
}

/* Action handler: the same steps as f2_func_0067A010 with its own offset table; it also activates the track banks after starting motion 0x1E or 0x1F. */
void func_00679730(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726A48;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unk10 = 0x8A;
        a->unkE = 0;
    } else if (a->unkB36 == 3) {
        a->act[2]++;
        func_00678E60(a, 0x28, 0);
        a->rot[1] = a->rot[1] + (s16)Thing_GetTargetAngle(a, target);
    } else if (a->unkB36 == 4 || a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x20, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[2] = 6;
            func_00678E60(a, 0x20, 0);
            target->unkB36 = 0x63;
        } else {
            if (a->unkE & 1) {
                func_00678E60(a, 0x1E, 0);
            } else {
                func_00678E60(a, 0x1F, 0);
            }
            activate_actor_animation_track_banks(a);
        }
    }
}

/* Action handler: step 0 hides the actor and, once the actor's row flag is set, takes its delay from the row and publishes the action record; step 1 counts the delay down, then shows the actor, starts the attached effect and motion 6; step 2 waits for the animation and counts down again before entering action 4 step 0xC. */
void func_0067FEE0(ActorF2 *a) {
    s16 left;
    u8 who;
    s16 delay;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkBBD = 1;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            who = a->unkBB0;
            delay = D_0071A071[who * 0x60];
            a->unkE = delay * 0x3C / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1, delay, who);
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[2]++;
            a->unkE = 4;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            func_00678E60(a, 6, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
            }
        }
        break;
    }
}

/* Action starter: advances the action, builds the matrix at 0x50 from the actor's rotation, hides the actor and sets its defaults, then takes the first active actor of kind 0x40 as its target; with no such actor, or when the target's row flag 1 is set, it enters action 3. */
void func_006537A0(ActorF2 *a) {
    ActorF2 *node;
    ActorF2 *found;

    node = D_24AFAC;
    a->act[0]++;
    found = NULL;
    func_00340310(a->rot[0], a->rot[1], a->rot[2], (Mat44 *)((u8 *)a + 0x50));
    a->unkCB0 |= 0x309;
    a->visible = 0;
    a->unk54F = 1;
    a->unk1A8 = (s32)D_007200A0;
    a->unkF0 = 1.0f;
    a->unkC9C = 0;
    a->unk520 = -1;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
    a->unkCE6 = 0xC0;
    a->unkCE5 = 0xC0;
    for (; node != NULL; node = node->next) {
        if (node->active != 0 && node->kind == 0x40) {
            found = node;
            break;
        }
    }
    a->target = found;
    if (found == NULL) {
        a->act[0] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->act[1] = 0;
        return;
    }
    a->unk550 = found->unk550;
    a->unk33 = found->unk33;
    if (D_0071A075[found->unkBB0 * 0x60] & 1) {
        a->act[0] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->act[1] = 0;
    }
}

/* Plays a sound when the animation event crosses the given frame: the sound is the base id plus 16 times the byte at 5, plus a random offset when the count is 2 or more. */
void func_0065C9F0(s32 frame, ActorF2 *a, s32 base, s32 count, f32 speed) {
    s32 sound;

    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed) != 0) {
        sound = base + a->unk5 * 0x10;
        if (count > 1) {
            sound += func_001ADEF0(1) % count;
        }
        request_spatial_actor_sound_bank12(a, sound, 0);
    }
}
