// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > weapons > strike_throw_and_aim_steps_f2.c */
/* File 2's characters with a weapon: a row of blows, a single shot or throw, and aiming while they walk. */

#include "common.h"
#include "strike_throw_and_aim_steps_f2.h"
#include "enums/actor_type.h"

/* Whether it aims up (0), ahead (1) or down (2).
   File 2 only. */
static inline void pick_aim_height(DrawObjFull *o) {
    if (flAbs(o->aimPitch) <= 0x1555) {
        o->aimHeight = 1;
    } else if (o->aimPitch > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
}

/* Counts a blow of our own character.
   File 2 only. */
static inline void count_own_shot(DrawObjFull *o) {
    if (is_locally_controlled_actor(o) == 1) {
        D_00389695[0] = 1;
        D_00389658[0]++;
    }
}

/* Strikes up to three times, each blow from its own frame on, high, ahead or low as it aims; a blow that hits a wall
   ends the row.
   Runs as entry 13 of the table that Char_RunWeaponAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepRowOfBlows(DrawObjFull *o) {
    u16 style = D_006E5945[(u16)o->weaponKind].kind;
    BlowTimes *times;
    s32 event;

    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    times = D_007293F8[o->aimHeight];
    if (o->act[2] >= 2 && o->act[2] < 0x14) {
        event = o->touched;
        if (event != 0) {
            o->touched = 0;
            if (o->touch1Type == 0xFF && o->touch1Index == 0xFF && o->touch2Type == 0xFF && o->touch2Index == 0xFF) {
                switch ((u8)event) {
                case 1:
                    o->act[2] = 0x14;
                    o->contactFlags |= 1;
                    Player_StartVibration(o, 5);
                    break;
                case 2:
                    break;
                }
            }
        }
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 1;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->fired = 1;
    case 1:
        o->act[2]++;
        switch (o->aimHeight) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E028);
            break;
        case 0:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E048);
            break;
        case 2:
            Char_StartMotion(o, D_0073285E[style].v, 0.0f, 10.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        count_own_shot(o);
        break;
    case 2:
    case 12:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        if (!(((ActorF2 *)o)->motionTracks < times->second)) {
            o->act[2] = 4;
            Char_SendUpdate(o, 1);
        }
        break;
    case 4:
        o->act[2]++;
        o->contactFlags |= 1;
        switch (o->aimHeight) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E030);
            break;
        case 0:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E050);
            break;
        case 2:
            Char_StartMotionRef(o, 0.0f, 16.0f, D_0071E058);
            break;
        }
        count_own_shot(o);
        break;
    case 5:
    case 13:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        if (o->aimHeight == 2) {
            o->actionFlags |= 2;
            Curve_SetOwnerMatrixF2(D_003967EC[o->handItem].model, (CurveRef *)D_007327A0, ((SecondMotion *)o)->at);
        }
        break;
    case 6:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        if (!(((ActorF2 *)o)->motionTracks < times->third)) {
            o->act[2] = 7;
            Char_SendUpdate(o, 1);
        }
        break;
    case 7:
        o->act[2]++;
        o->contactFlags |= 1;
        switch (o->aimHeight) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E038);
            break;
        case 0:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E058);
            break;
        case 2:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4E0);
            break;
        }
        count_own_shot(o);
        break;
    case 8:
    case 14:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        break;
    case 9:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        if (!(((ActorF2 *)o)->motionTracks < times->fourth)) {
            o->act[2] = 10;
            Char_SendUpdate(o, 1);
        }
        break;
    case 10:
        o->act[2]++;
        o->contactFlags |= 1;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E040);
        count_own_shot(o);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        break;
    case 20:
        o->act[2]++;
        Char_StartMotion(o, o->aimHeight + 0x300B, 0.0f, 6.0f);
        break;
    case 21:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            func_00557680(o);
        }
        break;
    }
}

/* Fires or throws once, then puts the weapon in place again; with empty hands it stands.
   Runs as entries 11 and 18 of the table that Char_RunWeaponAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepSingleShot(DrawObjFull *o) {
    u8 ended;
    u8 event;
    u8 row;

    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->timer0 = gOptions.halfRate ? 60 : 120;
        o->timer1 = 0;
        o->act[3] = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_0038ADE4[0]++;
        }
    case 20:
        o->fired = 1;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006F17BA[D_006E5945[(u16)o->weaponKind].kind][o->aimHeight], 0.0f, 4.0f);
        Actor_SetTrackRestartMarks(o);
        o->act[2]++;
        break;
    case 21:
        ended = Actor_AdvanceMotionTracks(o, o->motionSpeed);
        event = 0;
        if (o->touched) {
            event = o->touched;
            o->touched = 0;
            if (o->touch1Type == 0xFF && o->touch1Index == 0xFF && o->touch2Type == 0xFF && o->touch2Index == 0xFF) {
                event++;
            } else {
                event = 1;
            }
        }
        switch (D_006E5945[(u16)o->weaponKind].kind) {
        case 6:
        default:
            if (ended == 1) {
                o->act[2]++;
                if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo) {
                    o->status |= 0x80000000;
                    func_00631C50(o);
                }
            }
            break;
        case 9:
            switch (event) {
            case 1:
            case 2:
                if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo && gRoomItemId[o->handItem][0] != 0x6C) {
                    o->status |= 0x80000000;
                    func_00631C50(o);
                }
                break;
            case 3:
                break;
            }
            break;
        }
        break;
    case 22:
        o->act[2]++;
        o->contactFlags |= 1;
        row = o->act[1] == 0xB ? 6 : 9;
        Char_StartMotion(o, D_006F17C4[row][o->aimHeight], 0.0f, 10.0f);
        break;
    case 23:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            if ((u16)o->weaponKind == 0) {
                o->act[2]++;
            } else if (o->kind == gGame.playerNo) {
                start_step(o, 2, 1);
            } else {
                o->act[0] = 2;
                *(u8 *)&o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        }
        break;
    case 24:
        o->act[2]++;
        row = o->act[1] == 0xB ? 6 : 9;
        Char_StartMotion(o, D_006F17B8[row][0], 0.0f, 10.0f);
        break;
    case 25:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            stand_again(o, 10.0f);
        }
        break;
    }
}

/* Walks with the weapon drawn: action 1, step 0x32. The aim follows its target as the character walks, and each shot
   returns to the aim. A weapon that repeats goes on firing, a shot every four frames, for as long as the step stays in
   its firing pieces. With nothing loaded it only makes a sound and the aim starts again (our own player and NPCs).
   Pieces (act[2]): 0 starts and runs on into 10, which raises the aim; 11 holds it, and goes back to 10 when the aim
   moves between up, level and down; 20 fires; 21 to 23 play the shot.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepAimWhileWalking(DrawObjFull *o) {
    u32 flags;
    u16 style;
    u8 oldHeight;
    u32 tracked;
    u8 ended;

    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        stand_again(o, 0.0f);
        Char_SendUpdate(o, 1);
        return;
    }
    o->weaponKind = Char_GetHeldWeaponKind(o);
    style = D_006E5945[(u16)o->weaponKind].kind;
    flags = gWeapons[(u16)o->weaponKind].flags;
    tracked = flags & WEAPON_FOLLOWS_TARGET;
    oldHeight = o->aimHeight;
    if (tracked) {
        if (o->aimPitch == 0) {
            o->aimHeight = 1;
        } else if (o->aimPitch > 0) {
            o->aimHeight = 0;
        } else {
            o->aimHeight = 2;
        }
    } else {
        pick_aim_height(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 10;
        o->motionKind = 0x80;
        o->startingMotion = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        o->flags &= ~0x800;
        o->motion = 0;
        /* fallthrough */
    case 10:
        or_primary_motion_track_flags_82(o);
        if (tracked) {
            Char_StartAimPoseWhileWalking(o, 2);
            if (Char_StepWalkWhileAiming(o)) {
                advance_track_and_extract_motion(o, 0, 1.0f);
            }
        } else {
            Char_StartMotion(o, D_006F17B2[style][o->aimHeight], 0.0f, 10.0f);
        }
        Actor_SetTrackRestartMarks(o);
        o->act[2]++;
        o->act[3] = 0;
        break;
    case 11:
        if (tracked) {
            Char_AdvanceWithAimTrack((TrackedCharF2 *)o, 1.0f);
            advance_track_and_extract_motion(o, 0, 1.0f);
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f);
        }
        Char_TurnRootMoveToStick(o);
        Char_StepWalkWhileAiming(o);
        Char_StopAtTarget(o);
        Room_ClearUnusedScratch(o);
        if (o->aimHeight != oldHeight) {
            o->act[2] = 10;
        }
        break;
    case 20:
        if (gRoomItemCount[o->handItem][0] == 0 && (o->kind == gGame.playerNo || o->type == ACTOR_TYPE_NPC)) {
            request_actor_sound_or_class1_remap(o, 1);
            o->act[2] = 10;
            return;
        }
        o->startingMotion = 4;
        if (tracked) {
            Char_StartAimPoseWhileWalking(o, 1);
            if (flags & WEAPON_REPEATS) {
                Actor_SetTrackRestartMarks(o);
            }
            advance_track_and_extract_motion(o, 0, 1.0f);
        } else {
            Char_StartMotion(o, D_006F17B2[style][o->aimHeight], 0.0f, 10.0f);
        }
        o->status |= 0x80000000;
        func_00631C50(o);
        o->timer0 = 0;
        o->act[2]++;
        break;
    case 21:
        if (tracked) {
            ended = Char_AdvanceWithAimTrack((TrackedCharF2 *)o, 1.0f);
            advance_track_and_extract_motion(o, 0, 1.0f);
        } else {
            ended = Actor_AdvanceMotionTracks(o, 1.0f);
        }
        Char_TurnRootMoveToStick(o);
        Char_StepWalkWhileAiming(o);
        Char_StopAtTarget(o);
        Room_ClearUnusedScratch(o);
        /* match: the three firing pieces jump to one end; leaving the switch by break, 1 instruction more. */
        goto fire;
    case 22:
        o->act[2]++;
        Char_StartAimWalkMotion(o, 1);
        ended = Char_AdvanceWithAimTrack((TrackedCharF2 *)o, 1.0f);
        goto fire;
    case 23:
        ended = Char_AdvanceWithAimTrack((TrackedCharF2 *)o, 1.0f);
        advance_track_and_extract_motion(o, 0, 1.0f);
        goto fire;
    }
    return;
fire:
    if (!(flags & WEAPON_REPEATS)) {
        if (ended == 1) {
            o->motionSpeed = 1.0f;
            o->act[2] = 10;
        }
    } else {
        if (ended == 1) {
            /* match: a switch for one test; as an if, 3 instructions fewer. */
            switch (D_006E5945[(u16)o->weaponKind].kind) {
            case 8:
                Char_StartAimPoseWhileWalking(o, 1);
                break;
            }
            o->act[2] = 21;
        }
        if (o->timer0++ >= 3) {
            o->status |= 0x80000000;
            func_00631C50(o);
            if (o->act[3] < 0xFF) {
                o->act[3]++;
            }
            o->timer0 = 0;
        }
    }
}
