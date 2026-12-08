#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

/* Memory the symbol lists do not name, read by absolute address. */
#define D_003137AC (*(u8 *)0x3137AC)

typedef struct {
    u8 padC44[0xC44];
    f32 doorPos[3]; /* 0xC44 */
    u8 padC50[0xC5C - 0xC50];
    s16 doorTurn; /* 0xC5C */
} ActorDoorF2;

typedef struct {
    Vec3 pos; /* 0x00 */
    f32 pad; /* 0x0C */
} SpawnSpot;

extern u8 D_0071A05A[];
extern u8 D_0071A075[];
extern u8 D_24B1D0;
extern f32 D_249310;
extern u8 D_004912BD[];
extern f32 D_24918C;
extern SpawnSpot D_00725C00[];
extern u16 D_00728F40[][4];
extern ActorF2 *D_24B1F0;
extern u8 D_0071A04C[];
extern u8 D_0071E018[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00659EA0(ActorF2 *a, s32 motion, f32 start);
void func_0065A670(ActorF2 *a, s32 x);
void func_00658A80(ActorF2 *a);
/* match: no prototype, the callers pass one or two of its arguments. */
void func_006050D0();
void activate_actor_animation_track_banks(ActorF2 *a);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
s32 is_idle(void);
u16 func_001ADEF0(s32 n);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_0069F7A0(ActorF2 *a, f32 range);
void EvFlag_PutAsOurs();
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void *memset(void *p, s32 c, u32 n);
void or_primary_animation_track_flags_82(ActorF2 *a);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
void Char_StartMotion(ActorF2 *a, s32 id, f32 start, f32 blend);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
/* match: no prototype, the callers pass two or three of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();
s32 animation_event_crosses_frame_candidate_00543460(ActorF2 *o, s32 layer, f32 frame, f32 speed);
s32 Char_StepToDoorSpot(ActorF2 *o, u8 how);
void Player_CountHit(ActorF2 *o);
void Char_StartColorFade(ActorF2 *a, s32 a1, s32 b);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(ActorF2 *a);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(ActorF2 *a);
void save_actor_height_in_four_slot_bookmark_candidate(ActorF2 *a);
void spawn_actor_surface_height_effects_by_mode_candidate(ActorF2 *a, s32 mode);
void Char_StartMotionRef(ActorF2 *a, f32 start, f32 blend, void *ref);

/* Action handler: steps 0 and 1 start motion 0x12 or 0x13 and go to step 5; step 5 lowers the value at 0xB8 by the fall rate and, once it reaches the limit, hides the actor, copies the value at 0x542 to 0x540, sets its scale values from the resource float and moves it to a random one of four spots; step 6 counts down, then shows the actor, starts the attached effect and enters action 1. */
void func_0067DBA0(ActorF2 *a) {
    u8 *flags;
    f32 base;
    s16 left;
    SpawnSpot *spot;

    flags = D_0071A075 + a->unkBB0 * 0x60;
    *flags &= 0xF7;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2] = 5;
        func_00678E60(a, 0x12, 0);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 1:
        a->act[2] = 5;
        func_00678E60(a, 0x13, 0);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 5:
        a->unkB8 = a->unkB8 - D_249310;
        if (a->unkB8 <= D_24918C) {
            a->act[2]++;
            a->visible = 0;
            a->unk540 = a->unk542;
            base = read_category_resource_float_at_bba_index(a);
            a->unkBC = base;
            a->unkB8 = base;
            a->unkB4 = base;
            spot = &D_00725C00[func_001ADEF0(1) & 3];
            *(Vec3 *)a->pos = spot->pos;
            a->unkC = 2;
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 6:
        left = a->unkC - 1;
        a->unkC = left;
        if (left < 0) {
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            ((ActorAltF2 *)a)->unkBBB = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0);
        }
        break;
    }
}

/* Action handler: picks the motion from the table D_00728F40 by the byte at 0xBB3 and the row from the byte at 0xBB2 (row 3 while flag 8 is set), starts it and waits for the animation; the motion 0x2050 or the end of the animation restarts the action at step 1. */
void func_0064CA50(ActorF2 *a) {
    u8 row;
    u16 motion;

    row = a->unkBB2;
    if (a->unkBB8 & 8) {
        row = 3;
    }
    a->unk546 |= 0x18;
    a->unkBB8 |= 0x8000;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x29;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        motion = D_00728F40[a->unkBB3][row];
        if (motion == 0x2050) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 16.0f);
            activate_actor_animation_track_banks(a);
        } else {
            Char_StartMotion(a, (s16)motion, 0.0f, 20.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f)) {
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
        Char_StartMotion(a, 0x2050, 0.0f, 16.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: step 0 (or 0xFF) runs the animation and, on its flag, starts motion 0xE; step 1 waits until the value at 0x1E4 reaches 20 and starts motion 9; step 2 starts motion 0x10 at the flag and sets the height to 400, ending its protection at 26; step 3 runs the animation or the func_0069F7A0 test and restarts the actor at action 1 step 8. */
void func_0069AFA0(ActorF2 *a) {
    a->unk546 = 7;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x40;
    case 0:
        a->unkC9E = 1;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (((ActorAltF2 *)a)->unk1F1 & 0x40) {
            a->act[2] = 1;
            a->unk115 |= 1;
            or_primary_animation_track_flags_82(a);
            func_0069F480(a, 0xE, 0, 14.0f, 10.0f);
        }
        a->unkD87--;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(a->unk1E4 < 20.0f)) {
            a->act[2]++;
            func_0069F480(a, 9, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (((ActorAltF2 *)a)->unk1F1 & 0x40) {
            a->act[2]++;
            a->pos[1] = 400.0f;
            func_0069F480(a, 0x10, 0, 0.0f, 0.0f);
        }
        if (!(a->unk1E4 < 26.0f)) {
            a->unkBBD = 1;
            a->unk546 = 1;
            a->unk32 = 0xFF;
        }
        break;
    case 3:
        a->unk32 = 0xFF;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 24.0f) != 0) {
            a->act[0] = 1;
            a->act[1] = 8;
            a->act[2] = 0xFF;
            a->act[3] = 0;
        }
        break;
    }
}

/* Action handler: step 0 sends the contact effect and counts the hit, step 0xFF marks the actor's row (value -1 and flag 1) and starts motion 0x16 with a timer of 60 over the frame divisor; step 1 waits until the value at 0x1E4 reaches 44 and starts motion 0x1B, step 2 starts motion 0x17 at the animation flag; every call counts the timer down and raises event flag 0x3D when it runs out. */
void func_0069DFC0(ActorF2 *a) {
    u8 who;
    u8 *flags;
    s16 left;

    a->unk546 |= 4;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->unkCB0 |= 0x201;
    D_24B1F0 = (ActorF2 *)a->unk11C;
    switch (a->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(a, a->kind);
        Player_CountHit(D_24B1F0);
    case 0xFF:
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x46;
        }
        a->act[2] = 1;
        a->unkE = 0x3C / D_24B1D0;
        *(s16 *)(D_0071A04C + a->unkBB0 * 0x60) = -1;
        who = a->unkBB0;
        flags = D_0071A075 + who * 0x60;
        *flags |= 1;
        func_0069F480(a, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(a->unk1E4 < 44.0f)) {
            a->act[2]++;
            func_0069F480(a, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (((ActorAltF2 *)a)->unk1F1 & 0x40) {
            a->act[2]++;
            func_0069F480(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    default:
        a->unk546 |= 1;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        a->unkE = 0x7530;
        if (a->unkBD2 == 0) {
            EvFlag_PutAsOurs(0x3D, 1);
        }
    }
}

/* Action handler: step 0 shows the actor, copies the value at 0x542 to 0x540, sends the action record and, when func_0065A7E0 accepts, starts motion 0xA, otherwise it skips to step 0xFF; step 1 waits for the animation, drops the actor 150 units (scaled) and starts motion 2; step 2 starts motion 0xB when the actor has fallen to its floor level; step 3 sends the record and hands over to func_00658A80; every call copies the position to the three floats at 0x80. */
void func_006582F0(ActorF2 *a) {
    u8 who;

    a->unk546 |= 5;
    a->unkCB0 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        a->unk540 = a->unk542;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
        func_0065A670(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        if ((s8)func_0065A7E0(a) != 0) {
            func_00659EA0(a, 0xA, 0.0f);
            a->unkC48 = 0;
            who = a->unkBB0;
            D_0071A05A[who * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, who);
        } else {
            a->act[2] = 0xFF;
        }
        D_0071A075[a->unkBB0 * 0x60] = 0;
        func_006050D0(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            a->pos[1] += -150.0f * a->unkBC;
            func_00659EA0(a, 2, 10.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if (a->pos[1] < a->unk170 + 116.0f * a->unkBC) {
            a->act[2]++;
            func_00659EA0(a, 0xB, 0.0f);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkC48 = 0;
            who = a->unkBB0;
            D_0071A05A[who * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, who);
            func_00658A80(a);
        }
        break;
    }
    a->unk50[12] = a->pos[0];
    a->unk50[13] = a->pos[1];
    a->unk50[14] = a->pos[2];
}

/* Action handler for entering a door: step 0 enters state 0xB, requests the room owner when the actor has the byte at 0xABA, remembers the door spot from the actor's members and steps toward it; later steps keep stepping, start motion 0x2053 and run the animation (setting flag 0x10000 on the event frame), start the color fade, and step 4 either restarts the action (type 1) or runs the admitted cross-room action. */
void func_00645DD0(ActorF2 *a) {
    a->unk546 |= 0x1F;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x10000;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0xB;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        if (a->unkABA != 0 && a->type == 0) {
            request_room_owner_by_session_mode(a->kind);
        }
        a->unkBB8 |= 0x02000000;
        ((ActorDoorF2 *)a)->doorPos[0] = a->unkABC[0];
        ((ActorDoorF2 *)a)->doorPos[2] = a->unkABC[2];
        ((ActorDoorF2 *)a)->doorPos[1] = a->pos[1];
        ((ActorDoorF2 *)a)->doorTurn = a->unkAC8;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 2;
        }
        break;
    case 2:
        a->act[2]++;
        a->unk54B = 0xB;
        a->unkBC0 = 1.0f;
        Char_StartMotion(a, 0x2053, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(a, 0, 500.0f, a->unkBC0) != 0 && a->type == 0) {
            set_actor_flag_10000_and_local_status_byte_on_authority_candidate(a);
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) > 0) {
            a->act[2]++;
            Char_StartColorFade(a, 0xFF, D_003137AC != 0 ? 0xF : 0x1E);
        }
        break;
    case 4:
        if (a->type == 1) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        } else if (a->unkCF8 == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(a);
        }
        break;
    }
}

/* Action handler for a door jump: step 0 remembers the door spot and steps toward it; later steps start motion 0x1018, wait for it, fall until the actor reaches its floor height (0x170), start motion 0x1019 with the surface effects and wait again before restarting the actor at action 1 step 0x4A. */
void func_0064C4F0(ActorF2 *a) {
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
        save_actor_height_in_four_slot_bookmark_candidate(a);
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1018, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        if (a->pos[1] + a->unk4E4[1] <= a->unk170) {
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            a->pos[1] = a->unk170;
            a->act[2]++;
            func_1B85B0(a, 2, 0);
        }
        break;
    case 4:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        spawn_actor_surface_height_effects_by_mode_candidate(a, 1);
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkBC0) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        break;
    }
}

/* Action handler: step 0 enters state 0x80 and clears the speed vector, step 1 starts the motion reference D_0071E018; step 2 jumps to step 3 (motion 0x307B) when the flag at 0x116 is set and restarts the action when the animation ends; step 4 does the same after motion 0x307B. */
void func_00651290(ActorF2 *a) {
    if (Char_TakeMotionChange(a)) {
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
        a->unk54B = 0x80;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->unkD36 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        a->unkBE0 = 0;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 10.0f, D_0071E018);
        break;
    case 2:
        if (a->unk116 != 0) {
            a->unk116 = 0;
            a->unk115 |= 1;
            a->act[2] = 3;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotion(a, 0x307B, 0.0f, 10.0f);
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    }
}

/* Resets an actor's per-room state when it changes rooms: clears its flags and speed, wipes the twelve 32-byte track records from 0x1E4, clears the link words at 0xCF0 to 0xCF8 and the transition flags, then enters the room the way the session mode calls for (func_0063FBF0 or func_0063FE30) and tells the session. */
void func_00640100(ActorF2 *a) {
    u32 i;

    if (a->active != 0) {
        a->unkBB8 &= 0xFDFFFFFF;
        a->unkD36 = 0;
        clear_motion_links_over_node_tree(*(void **)((u8 *)a->unk34 + 0x820));
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        for (i = 0; i < 12; i++) {
            memset((u8 *)a + i * 0x20 + 0x1E4, 0, 0x20);
        }
        ((ActorFlagsF2 *)a)->unkBBC |= 0x08000000;
        ((ActorAltF2 *)a)->unkBE8 = 0;
        a->unkCF0 = -1;
        a->unkCF4 = 0;
        a->unkCF8 = 0;
        ((ActorFlagsF2 *)a)->unkBBC &= 0xFFFF3FFF;
        a->unkBB8 &= 0xF7FFE7FF;
        a->unkBB8 &= ~0x400;
        a->unk544 &= ~1;
        a->unkBA8 = 0;
        a->unk520 = 0;
        a->unk13F = 0;
        a->unkC74 = 0;
        if (a->unkAD4 == 2) {
            a->unkAD4 = 0;
        }
        if (is_idle() == 1) {
            if (a->kind == 0) {
                func_0063FBF0(a);
            } else {
                func_0063FE30(a);
            }
            if (a->unkBB4 != 0) {
                refresh_single_actor_active_room_transition_candidate(a, 0);
            }
        } else if (a->kind == D_004912BD[0]) {
            func_0063FBF0(a);
        } else {
            func_0063FE30(a);
        }
        route_session_op_two_zero_args(a->kind);
    }
}
