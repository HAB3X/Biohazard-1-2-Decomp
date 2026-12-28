/* FILE 2 ONLY | game > player > player_34_f2.c */
/* File 2's pieces of characters and monsters, not yet sorted into their own files: a character's lift, door and water
   steps (action 1), the per-frame runners and death steps of one monster family, glides to a place another player's
   machine sent, a monster's line attacks in the Underbelly, hit answers, animation blends, and freeing the online
   "claims" of players who have gone.

   A character or monster runs one action at a time (act[0]), a step of that action (act[1]) and pieces of the step
   (act[2]); each step below lists its pieces. Distances and places are in game units. Frames: 30 a second (gOptions
   .halfRate set; 60 only in File 2's COLLECTION); animation blends are in animation frames.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy.h"
#include "options.h"
#include "vu0.h"
#include "item.h"
#include "ver.h"
#include "hit_shapes.h"
#include "collection_f2.h"
#include "effect_parts.h"
#include "engine_models_and_animation_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"

s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void Enemy_PickNextAction(ActorF2 *a);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void or_primary_motion_track_flags_82(ActorF2 *a);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
void Partner_EnterOrLeaveRoom(ActorF2 *a, s32 mode);
void Char_StartMotion(ActorF2 *a, s32 id, f32 start, f32 blend);
void Enemy_SendChangedMessage(ActorF2 *a, s32 action);
s32 Motion_PassesFrame(ActorF2 *o, s32 layer, f32 frame, f32 speed);
s32 Char_StepToDoorSpot(ActorF2 *o, u8 how);
void Char_StartColorFade(ActorF2 *a, s32 a1, s32 b);
void Char_SetStopStatus(ActorF2 *a);
void Npc_TakePartnerThroughDoor(ActorF2 *a);
void Effect_RecordHeight(Actor *a);
void Char_StartMotionRef(ActorF2 *a, f32 start, f32 blend, void *ref);

/* The door spot and heading a player keeps at 0xC44 while walking there (ActorF2 has other members here). */
typedef struct {
    u8 padC44[0xC44];
    f32 doorPos[3]; /* 0xC44 */
    u8 padC50[0xC5C - 0xC50];
    s16 doorTurn; /* 0xC5C */
} ActorDoorF2;
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 bank, s32 id);
#include "lift_zone.h"
#include "actor_step.h"
#include "engine_starting_up_decls.h"
#include "enemy_splash.h"
#include "game_player_f2_decls.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "player_34_f2_decls.h"
s32 Enemy_GetTargetAngle(ActorF2 *t, ActorF2 *target);
s32 is_locally_controlled_actor(ActorF2 *a);
#define gOptionsHalfRate (*(u8 *)0x3137AC)
void Player_SetHealthClass(ActorF2 *a);
void start_actor_ce8_highbyte_increase(ActorF2 *a, s32 n, s32 value);

/* One function per variant (byte 5), copied to the stack before the call. */
extern void (*gHitEffects[])(ActorF2 *a, s32 id, s32 angle);
void Player_ClearFrameCounterD2C(ActorF2 *o);
s8 Boss_NearestMarkerLine(ActorF2 *a, f32 *out);
s8 Boss_PickLineAttack(ActorF2 *a);
void Actor_StartMotionOnAllTracks(ActorF2 *a, s32 set, s32 motion, f32 start,
        f32 blend);
#define gRoomCamerasCurrent (*(u8 *)0x3B31D5)

/* One function per variant (byte 5), copied to the stack before the call. */

/* The actor's point at 0xD84, which ActorF2 does not have as floats. */
typedef struct {
    u8 padD84[0xD84];
    f32 goal[3]; /* 0xD84 */
} ActorGoalF2;

void Enemy18_SetStepTimer();
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
void Enemy_TurnTowardPoint(ActorF2 *a, f32 *pos, s16 step);
void Enemy_SaveOldActionAndEnd(ActorF2 *a);
void route_claim_slot_owner_timer_update(s32 slot, s32 owner, s32 a, s32 b);
extern void (*D_0074FF70[])(ActorF2 *);
s8 Enemy_NoticesIfRunHere(ActorF2 *a, void *p, s32 x, s32 y, f32 range);
void Enemy44_PickMotion(ActorF2 *a, s32 x, s32 y);
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void Enemy41_StartMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
s32 Enemy_PickTarget(ActorF2 *a, s32 range);
void Enemy41_StartMotionB(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);

/* Gives back the number it is given, unchanged. It exists only so the rebuilt code matches the original: the glide
   steps divide by it, and the call makes the compiler read the frame count first, as the original does.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) an inline that returns its input, so the divisor is
   read first.

   Games: File 2 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}
extern void (*D_00720170[])(ActorF2 *a);
extern void (*D_007201B0[])(ActorF2 *a);
extern void (*D_00720190[])(ActorF2 *a);
f32 Enemy_GetScale(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
void Enemy_EnterAction(ActorF2 *a, s32 act,
                                                                                                  s32 step);
s32 Npc_MayInteractWith(ActorF2 *a, void *p, u32 range, s32 n, f32 far);
void Enemy_StartMotionF2(ActorF2 *a, s16 motion, f32 start, f32 blend);

/* Gets a character ready for the room it has just come into, once for each character as the room starts
   (Players_RoomStart). The player sees their character appear in the new room, standing where the door put it. It
   clears what the old room left: its movement, the model's animation links and the animation's move, all twelve
   animation layers, three words whose use is not known yet (unkCF0 to unkCF8), a held hit and a waiting reaction. Then
   it places the character in the room: offline, this machine's player through Player_RoomStartOwn and the others
   through Char_PlaceInNewRoom, and a computer partner also joins the room (Partner_EnterOrLeaveRoom); online,
   only this machine's own player uses Player_RoomStartOwn. Last it tells the game mode program the player is in the
   room.
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_ResetForRoomChange(ActorF2 *a) {
    u32 i;

    if (a->active != 0) {
        a->unkBB8 &= 0xFDFFFFFF;
        a->unkD36 = 0;
        /* Forget the old room: the animation links, the animation's move, every layer. */
        clear_motion_links_over_node_tree(*(void **)((u8 *)a->model + 0x820));
        /* The animation must not move it this frame. */
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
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
        a->motion = 0;
        a->hitPending = 0;
        a->unkC74 = 0;
        if (a->reactionPending == 2) {
            a->reactionPending = 0;
        }
        /* Put it in the new room: offline, the computer's partners come too. */
        if (is_session_offline() == 1) {
            if (a->kind == 0) {
                Player_RoomStartOwn(a);
            } else {
                Char_PlaceInNewRoom(a);
            }
            if (a->unkBB4 != 0) {
                Partner_EnterOrLeaveRoom(a, 0);
            }
        } else if (a->kind == gGamePlayerNo[0]) {
            Player_RoomStartOwn(a);
        } else {
            Char_PlaceInNewRoom(a);
        }
        route_session_op_two_zero_args(a->kind);
    }
}

/* Action 1, step 0xF: the character starts riding a lift up. Runs once a frame while the step lasts; the player sees
   the character play the going-up animation (motion 0x205D) and rise with the lift.
   Pieces (act[2]):
     0  others are told it is "going through a door or a lift" (motion kind 0x1A); runs on into piece 1
     1  start motion 0x205D, blended over 6 frames (at once when it comes from motion 0x205C)
     2  play the animation to its end
     3  ask the lift zone whether the top is reached (Zone_CheckLiftFloor going up): "not there yet" (1) plays one more
        frame and goes back to piece 2; reached, or no lift (0, 2 or 3), goes on to step 0x34 (Player_LiftWait)
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_LiftEnterUp(ActorF2 *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    a->moveFlags |= 0xF;
    a->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        a->motionKind = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x205D, 0.0f, a->motion == 0x205C ? 0.0f : 6.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, a->unkBC0) > 0) {
            a->act[2] = 3;
        }
        break;
    case 3:
        switch ((u8)Zone_CheckLiftFloor(0, (DrawObjFull *)a)) {
        case 0:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            break;
        case 1:
            Actor_AdvanceMotionTracks(a, a->unkBC0); /* move the animation on by one frame */
            a->act[2] = 2;
            break;
        default:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            break;
        }
        break;
    }
}

/* Action 1, step 0x10: the same as Player_LiftEnterUp for riding a lift down. The player sees the going-down animation
   (motion 0x205E); piece 3 asks the lift zone whether the bottom is reached (Zone_CheckLiftFloor going down), and
   reached or no lift goes on to step 0x34 (Player_LiftWait).
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_LiftEnterDown(ActorF2 *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    a->moveFlags |= 0xF;
    a->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        a->motionKind = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x205E, 0.0f, a->motion == 0x205C ? 0.0f : 6.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, a->unkBC0) > 0) {
            a->act[2] = 3;
        }
        break;
    case 3:
        switch ((u8)Zone_CheckLiftFloor(1, (DrawObjFull *)a)) {
        case 0:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            break;
        case 1:
            Actor_AdvanceMotionTracks(a, a->unkBC0); /* move the animation on by one frame */
            a->act[2] = 2;
            break;
        default:
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            break;
        }
        break;
    }
}

/* Action 1, step 0x1B: the character goes through a sliding door. Runs once a frame while the step lasts; nothing can
   hit the character meanwhile. The player sees it move 120 game units with animation 0x204B, play animation 0x2024 and
   stand again.
   Pieces (act[2]):
     0     others are told it is doing motion kind 0xD (not named yet); runs on into piece 1
     1     start motion 0x204B over 10 frames and begin adding up how far the animation moves it sideways
     2     add each frame's sideways move; at 120 game units start motion 0x2024
     3     when that animation ends, move the player's own job of kind 4 on (Job_SendOwnKind4ToStep5F2: the door job)
     0xFF  back to standing (action 1, step 0); this machine's player also drops the stick way kept over a camera cut
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_DoorSlideOut(ActorF2 *a) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    a->moveFlags |= 0xD;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x40;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkBB8 |= 0x800;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0xD; /* what others see it doing: number 0xD (not named yet) */
        a->unkD14 = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
        a->unkBB8 |= 0x04000000;
    case 1:
        a->act[2]++; /* on to the next piece */
        a->unkBC0 = 1.0f;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x204B, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        ((DrawObjFull *)a)->moveSum[0] = a->rootMove[0];
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, a->unkBC0); /* move the animation on by one frame */
        ((DrawObjFull *)a)->moveSum[0] += a->rootMove[0];
        if (!(flAbs(((DrawObjFull *)a)->moveSum[0]) < 120.0f)) {
            a->act[2]++; /* on to the next piece */
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(a);
            Char_StartMotion(a, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, a->unkBC0) == 1) {
            Job_SendOwnKind4ToStep5F2(a);
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (is_locally_controlled_actor(a) == 1) {
            ((DrawObjFull *)a)->keepDirection = 0;
            ((DrawObjFull *)a)->cutStick = 0;
        }
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Action 1, step 0x2B: the character goes out through a door. Runs once a frame while the step lasts; nothing can hit
   it. The player sees the character walk to the door, play the go-through animation (motion 0x2053) and fade out.
   Pieces (act[2]):
     0  others are told motion kind 0xB (not named yet); a player at a door tells the other players' machines it has
        left its room (announce_own_player_left_room); it remembers the door's spot and heading and starts walking
        there
     1  keep walking to the spot (Char_StepToDoorSpot) until it is there
     2  start motion 0x2053 (blend -8, -16 in danger)
     3  at the animation's frame 500 a player stops (Char_SetStopStatus); when it ends the character fades out over
        half a second (15 frames at 30 a second)
     4  an NPC goes back to standing (action 1, step 0); a player with no partner going along (unkCF8 0) takes its
        partner through the door (Npc_TakePartnerThroughDoor)
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_DoorExit(ActorF2 *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x10000;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
        if (a->atDoor != 0 && a->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(a->kind); /* tell the other players' machines it has left its room */
        }
        a->unkBB8 |= 0x02000000;
        ((DrawObjFull *)a)->moveStart[0] = a->standPos[0];
        ((DrawObjFull *)a)->moveStart[2] = a->standPos[2];
        ((DrawObjFull *)a)->moveStart[1] = a->pos[1];
        ((DrawObjFull *)a)->moveHeading = a->standHeading;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 2;
        }
        break;
    case 2:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        a->unkBC0 = 1.0f;
        Char_StartMotion(a, 0x2053, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        break;
    case 3:
        if (Motion_PassesFrame(a, 0, 500.0f, a->unkBC0) != 0 && a->type == ACTOR_TYPE_PLAYER) {
            Char_SetStopStatus(a);
        }
        if ((s8)Actor_AdvanceMotionTracks(a, a->unkBC0) > 0) {
            a->act[2]++; /* on to the next piece */
            Char_StartColorFade(a, 0xFF, gOptions.halfRate != 0 ? 0xF : 0x1E);
        }
        break;
    case 4:
        if (a->type == ACTOR_TYPE_NPC) {
            a->motionKind = 0; /* what others see it doing: nothing special */
            a->unk544 &= ~1;
            /* Back to action 1 (moving about normally), standing. */
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else if (a->unkCF8 == 0) {
            Npc_TakePartnerThroughDoor(a);
        }
        break;
    }
}

/* Action 1, steps 0x45 and 0x5C: the character comes out of a lift in the new room. Runs once a frame while the step
   lasts; the player sees the character fade in and ride the last stretch, up (step 0x45, motion 0x205D) or down (motion
   0x205E).
   Pieces (act[2]):
     0  work out its health class (fine, caution, danger), put it at its standing place, and start fading it in over
        half a second (15 frames); others are told motion kind 0x1A ("going through a door or a lift"); runs on into
        piece 1
     1  start the motion, blended over 6 frames, and note the distance still to ride (walkOn, game units)
     2  take each frame's height change off that distance; when it is used up, the character cannot be hit for one
        second (30 frames), goes on to step 0x34 (Player_LiftWait) and the other machines are told its new step
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_LiftArrive(ActorF2 *a) {
    s32 motion;
    f32 left;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    ((ActorFlagsF2 *)a)->unkBBC |= 0x10000;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        Player_SetHealthClass(a); /* work out fine / caution / danger from its health */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        a->motionKind = 0x1A;
        a->unkD14 = 1;
        *(Vec3 *)a->pos = *(Vec3 *)a->standPos;
        Char_SaveStart(a); /* remember where it stands as this begins */
        start_actor_ce8_highbyte_increase(a, 0, gOptionsHalfRate != 0 ? 0xF : 0x1E);
        a->unkBC0 = 1.0f;
        a->act[2]++; /* on to the next piece */
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        if (a->act[1] == 0x45) {
            motion = 0x205D;
        } else {
            motion = 0x205E;
        }
        Char_StartMotion(a, (s16)motion, 0.0f, 6.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC58 = a->walkOn;
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, a->unkBC0); /* move the animation on by one frame */
        left = a->unkC58 - flAbs(a->rootMove[1]);
        a->unkC58 = left;
        if (left <= 0.0f) {
            a->noHitTimer = gOptionsHalfRate != 0 ? 0x1E : 0x3C;
            a->act[0] = 1;
            a->act[1] = 0x34;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            Char_SendUpdate(a, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    }
}

/* Action 1, step 0x34: the character stands in a moving lift. Runs once a frame while the step lasts; the player sees
   the character's lift-riding animation (motion 0x205F), blended in over 6 frames (at once from motion 0x205C), loop at
   normal speed.
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_LiftWait(ActorF2 *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    a->moveFlags |= 0xF;
    a->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        a->motionKind = 0x1A;
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
    case 1:
        a->act[2]++; /* on to the next piece */
        a->unkBC0 = 1.0f;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x205F, 0.0f, a->motion == 0x205C ? 0.0f : 6.0f);
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, a->unkBC0); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, steps 0x48 and 0x49: the character plays an animation it was given (motion unkFF0, set before the step
   starts; what sets it is not worked out yet). Runs once a frame while the step lasts; others are told motion kind 0x20
   (not named yet).
   Pieces (act[2]):
     0  note the start; runs on into piece 1
     1  start the animation on every layer at once. Step 0x48 uses the character's own layer set; step 0x49 its normal
        one, and when a second animation is given (unkFF2) it switches to it if the first is already playing, and waits
        5 to 14 rounds of the animation (picked at random) before it switches again
     2  play it; at each end of the animation, count a round (unkFD4) when unk1F0 is 0 (what it marks is not known
        yet), or, for step 0x49 with two animations, count the wait down and go back to piece 1 when it is spent
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayScriptedMotion(ActorF2 *a) {
    s32 motion;

    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x20; /* what others see it doing: number 0x20 (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
        a->act[2]++; /* on to the next piece */
    case 1:
        a->act[2]++; /* on to the next piece */
        motion = a->unkFF0;
        switch (a->act[1]) {
        case 0x48:
            a->unkCE8 = 0;
            a->unkCE9 = a->unkBB1 != 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(a);
            Actor_StartMotionOnAllTracks(a, a->unk518, motion, 0.0f, 0.0f);
            break;
        case 0x49:
            if (a->unkFF2 != 0) {
                motion = (s16)(a->unk1F2 == motion ? a->unkFF2 : motion);
                a->timer3 = random_number(1) % 10 + 5;
            }
            a->unkCE8 = 0;
            a->unkCE9 = 0xA;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(a);
            Actor_StartMotionOnAllTracks(a, (s32)a->anims, motion, 0.0f, 0.0f);
            break;
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            if (a->unk1F0 == 0) {
                a->unkFD4++;
            } else if (a->act[1] == 0x49 && a->unkFF2 != 0) {
                if (a->timer3 != 0) {
                    a->timer3--;
                } else {
                    a->act[2] = 1;
                }
            }
        }
        break;
    }
}

/* Action 1, step 0x56: the character walks to a spot by a door and plays animation 0x1016 there. Runs once a frame
   while the step lasts; nothing can hit it. Others are told motion kind 0x21 (not named yet).
   Pieces (act[2]):
     0     keep the spot and heading to walk to (doorPos and doorTurn, at 0xC44 and 0xC5C) and start walking there
     0xF0+ keep walking (Char_StepToDoorSpot's own pieces) until it is there, then piece 1
     1     start motion 0x1016 (blend -8, -16 in danger)
     2     play it to its end
     3     go on to step 0x4A (not worked out yet)
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_DoorEnter(ActorF2 *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    a->moveFlags |= 0x17;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
        /* The animation must not move it this frame. */
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        ((ActorDoorF2 *)a)->doorPos[0] = a->standPos[0];
        ((ActorDoorF2 *)a)->doorPos[2] = a->standPos[2];
        ((ActorDoorF2 *)a)->doorPos[1] = a->pos[1];
        ((ActorDoorF2 *)a)->doorTurn = a->standHeading;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x1016, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        break;
    }
}

/* Action 1, step 0x57: the character walks to a spot by a door (in Char_StepToDoorSpot's way 3) and plays animation
   0x1017, then stands. Runs once a frame while the step lasts; nothing can hit it. Others are told motion kind 0x21. An
   animation change ordered from outside sends it straight to step 0x4A.
   Pieces (act[2]):
     0     keep the spot and heading to walk to and start walking there
     0xF0+ keep walking until it is there, then piece 1
     1     start motion 0x1017, blended over 20 frames
     2     play it to its end
     0xFF  back to standing (action 1, step 0), blended over 16 frames
   In: a, the character. Out: nothing.
   Name: worked out from what it does (whether this is going in or out is not settled; the name says in).

   Games: File 2 only.
   Versions: Japanese. */
void Player_DoorEnterQuick(ActorF2 *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    a->moveFlags |= 0x17;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a)) {
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
        /* The animation must not move it this frame. */
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        ((DrawObjFull *)a)->moveStart[0] = a->standPos[0];
        ((DrawObjFull *)a)->moveStart[2] = a->standPos[2];
        ((DrawObjFull *)a)->moveStart[1] = a->pos[1];
        ((DrawObjFull *)a)->moveHeading = a->standHeading;
        Char_StepToDoorSpot(a, 3);
        break;
    default:
        if (Char_StepToDoorSpot(a, 3)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x1017, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, a->unkBC0)) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 16.0f); /* the standing animation, blended in over 16 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Action 1, step 0x58: the character walks to a spot, drops down into water and lands with a splash. Runs once a frame
   while the step lasts; nothing can hit it. Others are told motion kind 0x21.
   Pieces (act[2]):
     0     keep the spot and heading to walk to and start walking there
     0xF0+ keep walking until it is there, then piece 1
     1     note its height (Effect_RecordHeight) and start the drop, motion 0x1018 (blend -8, -16 in danger)
     2     play it to its end
     3     fall until it reaches the floor, then play the landing sound
     4     start the landing, motion 0x1019 (over 20 frames), with a water splash
     5     play it to its end
     0xFF  go on to step 0x4A (not worked out yet)
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_DropIntoWater(ActorF2 *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    a->moveFlags |= 0x17;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
        /* The animation must not move it this frame. */
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        ((DrawObjFull *)a)->moveStart[0] = a->standPos[0];
        ((DrawObjFull *)a)->moveStart[2] = a->standPos[2];
        ((DrawObjFull *)a)->moveStart[1] = a->pos[1];
        ((DrawObjFull *)a)->moveHeading = a->standHeading;
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++; /* on to the next piece */
        Effect_RecordHeight(&a->actor);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x1018, 0.0f, a->unkBB2 == 2 ? -16.0f : -8.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, a->unkBC0) == 1) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        if (a->pos[1] + a->rootMove[1] <= a->floorY) {
            /* The animation must not move it this frame. */
            a->rootMove[0] = 0.0f;
            a->rootMove[1] = 0.0f;
            a->rootMove[2] = 0.0f;
            a->pos[1] = a->floorY;
            a->act[2]++; /* on to the next piece */
            Actor_PlayKindSound(a, 2, 0);
        }
        break;
    case 4:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x1019, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Eff_SpawnWaterSplash((DrawObjFull *)a, 1);
        break;
    case 5:
        if ((s8)Actor_AdvanceMotionTracks(a, a->unkBC0) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        break;
    }
}

/* Action 1, step 0x62: the character's condition (fine, caution, danger) has just changed, and it plays the animation
   for that change, then stands. Char_StepStand starts it, and the step table runs it once a frame while it lasts. The
   player sees the character's change-of-condition animation, as when a character in danger is healed. The animation
   comes from the table D_00728F40, by the old condition (prevCondition) and the new one (condition; the fourth column
   while status bit 8, dying, is set): from danger to fine or caution it is motion 0x102A; from old conditions 3 and 4,
   motion 0x102B to fine or caution and 0x102C to danger; every other change has none.
   Pieces (act[2]):
     0  others are told motion kind 0x29 (not named yet); runs on into piece 1
     1  start the change's animation over 20 frames; with none (the table gives the standing animation, 0x2050), go
        straight back to standing (action 1, step 0, piece 1)
     2  play it to its end
     3  back to standing (action 1, step 0, piece 1), blended over 16 frames
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayConditionMotion(ActorF2 *a) {
    u8 row;
    u16 motion;

    row = a->unkBB2;
    if (a->unkBB8 & 8) {
        row = 3;
    }
    a->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, flag 0x10 (not known yet) */
    a->unkBB8 |= 0x8000;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x29; /* what others see it doing: number 0x29 (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        motion = D_00728F40[a->unkBB3][row];
        if (motion == 0x2050) {
            a->motionKind = 0; /* what others see it doing: nothing special */
            a->unk544 &= ~1;
            /* Back to action 1 (moving about normally), standing. */
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            Char_StartMotion(a, 0x2050, 0.0f, 16.0f); /* the standing animation, blended in over 16 frames */
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            Char_StartMotion(a, (s16)motion, 0.0f, 20.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f)) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 16.0f); /* the standing animation, blended in over 16 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Steps 0xF and 0x10 of File 2's second action-1 table (D_0071FFB0): the character plays a reaction animation
   (D_0071E018), and a second one (motion 0x307B) if something touches it meanwhile. Runs once a frame while the step
   lasts. What the reaction looks like is not worked out yet; the name says duck or crouch.
   Pieces (act[2]):
     0  others are told motion kind 0x80 (not named yet); it stops the character and the animation's move
     1  start the reaction, blended over 10 frames
     2  if it is touched meanwhile, piece 3; when the animation ends, back to standing
     3  start motion 0x307B over 10 frames
     4  when it ends, back to standing (action 1, step 0)
   An animation change ordered from outside sends it straight back to standing.
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_DuckOrCrouchReact(ActorF2 *a) {
    if (Char_TakeMotionChange(a)) {
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unkBC0 = 1.0f;
        a->unkD36 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        a->unkBE0 = 0;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 10.0f, D_0071E018);
        break;
    case 2:
        if (a->touched != 0) {
            a->touched = 0;
            a->contactFlags |= 1;
            a->act[2] = 3;
        }
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->motionKind = 0; /* what others see it doing: nothing special */
            a->unk544 &= ~1;
            /* Back to action 1 (moving about normally), standing. */
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 3:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x307B, 0.0f, 10.0f);
        break;
    case 4:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->motionKind = 0; /* what others see it doing: nothing special */
            a->unk544 &= ~1;
            /* Back to action 1 (moving about normally), standing. */
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    }
}

/* Action 0 of enemy type 63 (the start of its update table D_00720090): sets it up the first frame it exists. Type 63
   is a hidden companion of an enemy of type 64 (which monsters these are is not worked out yet): it is not drawn, it
   casts a shadow, and it follows the first type-64 enemy in the room, taking that enemy's variant. It builds its
   place-and-turn table (matrix) from its angles, sets its starting values and finds the type-64 enemy. With none, or
   when that enemy's group is already dead (gEnemySets flag 1), it goes straight to action 3.
   In: a, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_InitFollower(ActorF2 *a) {
    ActorF2 *node;
    ActorF2 *found;

    node = gEnemyList;
    a->act[0]++;
    found = NULL;
    Mtx_SetAngles(a->rot[0], a->rot[1], a->rot[2], (Mat44 *)a->mtx);
    a->enemyFlags |= 0x309;
    a->visible = 0; /* not drawn */
    a->castsShadow = 1;
    a->shadowDef = (s32)D_007200A0;
    a->moveScale = 1.0f;
    a->unkC9C = 0;
    a->motion = -1;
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
    a->variant = found->variant;
    if (gEnemySets[found->set].dead & 1) {
        a->act[0] = 3;
        a->act[3] = 0;
        a->act[2] = 0;
        a->act[1] = 0;
    }
}

/* Moves enemy type 63 by its animation's move for this frame, every frame from its update (Actor_UpdateByTable). The
   animation's move (rootMove) is turned the way the enemy faces; only the up-and-down part is kept, scaled by unkC58,
   and the whole is scaled by the enemy's size (moveScale).
   In: a, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_ApplyScaledRootMove(ActorF2 *a) {
    f32 move[3];
    Mat44 rot;
    Mat44 scale;

    flmatInit((f32 *)&rot);
    Mtx_SetAngles(a->rot[0], a->rot[1], a->rot[2], &rot);
    flmatMakeScale((f32 *)&scale, 0.0f, a->unkC58, 0.0f);
    flmatMul33_2((f32 *)&rot, (f32 *)&scale);
    flvecApplyMat33(move, a->rootMove, (f32 *)&rot);
    move[0] *= a->moveScale;
    move[1] *= a->moveScale;
    move[2] *= a->moveScale;
    a->pos[0] += move[0];
    a->pos[1] += move[1];
    a->pos[2] += move[2];
}

/* Counts the shown enemies of type 63 that are in action 2. Only a variant-2 enemy (its variant byte, unk5) counts; for
   any other variant the answer is 0. Enemy_WakeUp waits until this is 0 before it goes after its target.
   In: a, the enemy asking. Out: how many there are.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 Enemy_CountActiveKind3F(ActorF2 *a) {
    ActorF2 *node;
    s8 count;

    count = 0;
    node = gEnemyList;
    switch (a->unk5) {
    case 2:
        while (node != NULL) {
            if (node->active != 0 && node->kind == 0x3F && node->visible == 1 && node->act[0] == 2) {
                count++;
            }
            node = node->next;
        }
        break;
    }
    return count;
}

/* Online: a monster glides to the place and heading another player's machine sent for it, over 10 frames (a third of a
   second), then takes the action, step and timers that machine sent. Action 1, step 0xE of its family's table
   (f2_D_00720130). The player sees the monster slide smoothly into place instead of jumping.
   Pieces (act[2]):
     0  split the whole move and turn into 10 equal parts and start motion 2
     1  each frame add one part; after the tenth, put it exactly at the sent place and heading and take the sent action
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SlideToSavedPos10(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        Actor_ChangeMotion(a, 2, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Action 2 of one File 2 monster family (its action table D_00720110, entry 2): runs the monster's current step of
   action 2 from the step table D_00720170, once a frame. On the step's first frame (piece 0) it shows the monster, runs
   Enemy_ChangeShape (not named yet; 1 when unkBBB is past unkBC4, else 0), sets its size from its type
   (Enemy_GetScale),
   offline its push weight, and for variant 0 its shadow (D_00720940).
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_UpdateClassA(ActorF2 *a) {
    f32 size;

    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->castsShadow = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                Enemy_ChangeShape(a, 1);
            } else {
                Enemy_ChangeShape(a, 0);
            }
            size = Enemy_GetScale(a);
            a->scaleX = a->scaleY = a->scaleZ = size;
        }
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = Actor_GetPushWeight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5];
        }
    }
    /* Run the current step of action 2. */
    D_00720170[a->act[1]](a);
}

/* Action 3 of the same monster family (D_00720110, entry 3): the same as Enemy_UpdateClassA, with the step table
   D_00720190. Every frame it also marks the monster's group as hurt (gEnemySets flag 0x10), and once its health is gone
   nothing can hit it any more.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_UpdateClassB(ActorF2 *a) {
    f32 size;

    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[a->set].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->castsShadow = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                Enemy_ChangeShape(a, 1);
            } else {
                Enemy_ChangeShape(a, 0);
            }
            size = Enemy_GetScale(a);
            a->scaleX = a->scaleY = a->scaleZ = size;
        }
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = Actor_GetPushWeight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5];
        }
    }
    /* Run the current step of action 3. */
    D_00720190[a->act[1]](a);
}

/* Action 4 of the same monster family (D_00720110, entry 4), its dying: the same as Enemy_UpdateClassA, with the step
   table D_007201B0 (Enemy_DeathCollapse, Boss_DeathUnderbelly). Once its health is gone nothing can hit it, and it sets
   its hit size and size only in steps 0 to 3.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_UpdateClassC(ActorF2 *a) {
    f32 size;

    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->castsShadow = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2 && a->act[1] < 4) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                Enemy_ChangeShape(a, 1);
            } else {
                Enemy_ChangeShape(a, 0);
            }
            size = Enemy_GetScale(a);
            a->scaleX = a->scaleY = a->scaleZ = size;
        }
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = Actor_GetPushWeight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5];
        }
    }
    /* Run the current step of action 4. */
    D_007201B0[a->act[1]](a);
}

/* Action 4, step 2 of the same monster family: the monster dies. Runs once a frame while the step lasts; nothing can
   hit it. The player sees it play motion 0x13 over and over for a while, then motion 0x14 or 0x15.
   Pieces (act[2]):
     0  no health left; it turns round if it was in motion 0x18, and starts motion 0x13
     1  each time the animation comes round, count timer1 down; when it passes 0, start motion 0x14 (variant 0) or 0x15
     2  when that ends, go on to action 4, step 3
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_DeathCollapse(ActorF2 *a) {
    s16 left;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x301;
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->hp = 0; /* no health left */
        if (a->motion == 0x18) {
            a->rot[1] += -0x8000;
        }
        Actor_ChangeMotion(a, 0x13, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
            left = a->timer1 - 1;
            a->timer1 = left;
            if (left < 0) {
                a->act[2]++; /* on to the next piece */
                if (a->unk5 == 0) {
                    Actor_ChangeMotion(a, 0x14, 0.0f);
                    return;
                }
                Actor_ChangeMotion(a, 0x15, 0.0f);
                return;
            }
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_ChangeAction(a, 4, 3);
        }
        break;
    }
}

/* Action 4, step 4 of the same monster family: its death in the Underbelly scenario. Runs once a frame while the step
   lasts; nothing can hit it. The player sees it play its death animation (motion 0x16) at a fixed spot of room 0x20.
   Pieces (act[2]):
     0  no health left, no shadow, its group marked dead. In the Underbelly's room 0x20 it is put at a fixed spot
        (11650, -2700, 2150), facing a quarter turn round, and the room's runner raises event flag 0x2E if it is not
        up yet; then motion 0x16 starts
     1  when the animation ends, the room's runner raises event flag 0x2F if it is not up yet (what these two flags
        start is not worked out yet)
     2  the animation goes on playing
     5  (set from elsewhere) the same spot, with motion 0x16 from its frame 350, then piece 1
   The room's runner is the player whose machine runs the room (get_first_room_owner).
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Boss_DeathUnderbelly(ActorF2 *a) {
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->hp = 0; /* no health left */
        a->castsShadow = 0;
        gEnemySets[a->set].dead = 1;
        if (gOptions.scenario == SCENARIO_UNDERBELLY && gOptions.room == 0x20) {
            if (gGamePlayerNo[0] == get_first_room_owner(((ActorFlagsF2 *)a)->unk1E2)) {
                if (!(gWorldState.flagBanks[6][1] & 0x4000)) {
                    EvFlag_PutAsOurs(0x2E, 1);
                }
            }
            a->pos[0] = 0x2D82;
            a->pos[1] = -0xA8C;
            a->pos[2] = 0x866;
            *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
            a->rot[1] = -0x4000;
        }
        Actor_ChangeMotion(a, 0x16, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            if (gGamePlayerNo[0] == get_first_room_owner(((ActorFlagsF2 *)a)->unk1E2)
                && !(gWorldState.flagBanks[6][1] & 0x8000)) {
                EvFlag_PutAsOurs(0x2F, 1);
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        a->act[2] = 1;
        if (gOptions.scenario == SCENARIO_UNDERBELLY) {
            if (gOptions.room == 0x20) {
                a->pos[0] = 0x2D82;
                a->pos[1] = -0xA8C;
                a->pos[2] = 0x866;
                *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
                a->rot[1] = -0x4000;
            }
        }
        Actor_ChangeMotion(a, 0x16, 350.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Action 5, step 1 of the same monster family (D_007201D0): a monster comes back. Runs once a frame while the step
   lasts; walls do not stop it. The player sees it appear (motion 0xA), fall (motion 2) and land (motion 0xB).
   Pieces (act[2]):
     0     show it, give it full health, tell the other machines (messages 8 and 0x32); when Enemy18_ClingToWall (not
     named yet) says it may come, start motion 0xA, else piece 0xFF (it waits there); it forgets its old targets
     1     when the animation ends, move it 150 game units down (times its size) and start motion 2 (the fall)
     2     when it is within 116 game units (times its size) of the floor, start the landing, motion 0xB
     3     when that ends, tell the other machines again and pick its next action (Enemy_PickNextAction)
   Every frame it also puts its place into its place-and-turn table (matrix).
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_Revive(ActorF2 *a) {

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->enemyFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        a->hp = a->maxHp;
        Enemy_SendChangedMessage(a, 8);
        Enemy_ChangeShape(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        if ((s8)Enemy18_ClingToWall(a) != 0) {
            Actor_ChangeMotion(a, 0xA, 0.0f);
            a->unkC48 = 0;
            gEnemySets[a->set].hiddenStep = 0;
            Enemy_SendChangedMessage(a, 0x32);
        } else {
            a->act[2] = 0xFF;
        }
        gEnemySets[a->set].dead = 0;
        Enemy_ForgetTargets(a);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            a->pos[1] += -150.0f * a->scaleZ;
            Actor_ChangeMotion(a, 2, 10.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (a->pos[1] < a->floorY + 116.0f * a->scaleZ) {
            a->act[2]++; /* on to the next piece */
            Actor_ChangeMotion(a, 0xB, 0.0f);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->unkC48 = 0;
            gEnemySets[a->set].hiddenStep = 0;
            Enemy_SendChangedMessage(a, 0x32);
            Enemy_PickNextAction(a);
        }
        break;
    }
    a->mtx[12] = a->pos[0];
    a->mtx[13] = a->pos[1];
    a->mtx[14] = a->pos[2];
}

/* Picks what a monster of this family does next. It notes the action and step it was in, starts the next one from its
   first piece, lets the chooser for its variant (D_00720238, by the variant byte unk5) pick the action, and sets the
   waits that go with it (Enemy18_SetStepTimer). Runs when a step ends: after it comes back, follows a route or wakes
   others.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickNextAction(ActorF2 *a) {
    CallTable1 table;

    table = D_00720238;
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    table.fn[a->unk5](a);
    Enemy18_SetStepTimer(a);
    a->unkC54 = 1;
}

/* Chooses the next action for the same monster family in its fight along a room's long side (entry 0x10 of D_00720210).
   The player sees the monster start its next move.
     more than 50 game units short of x 11488                          action 1, step 0xD
     it notices a player within its reach (Npc_MayInteractWith)        attack 5 (action 2, step 5)
     its wait (unkD26) is over and the target is nearer than unkBD8    attack 6 (action 2, step 6)
     otherwise                                                         a move along a line (Boss_PickLineAttack), or
                                                                       wait (action 1, step 3)
   Only the machine that runs the room may start an action-2 move; any other machine waits (action 1, step 3) instead.
   In: a, the monster; p, the player to test. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Boss_ChooseNextAction(ActorF2 *a, void *p) {
    if (!((f32)0x2CE0 - a->pos[0] <= 50.0f)) {
        a->act[0] = 1;
        a->act[1] = 0xD;
    } else if (Npc_MayInteractWith(a, p, 0x3FFC, 0x11, a->chaseRange) != 0) {
        a->act[0] = 2;
        a->act[1] = 5;
    } else if (((ActorAltF2 *)a)->unkD26 <= 0 && a->targetDist < a->unkBD8) {
        a->act[0] = 2;
        a->act[1] = 6;
    } else if (Boss_PickLineAttack(a) == 0) {
        a->act[0] = 1;
        a->act[1] = 3;
    }
    if (gGamePlayerNo[0] != get_first_room_owner(a->room) && a->act[0] == 2) {
        a->act[0] = 1;
        a->act[1] = 3;
    }
}

/* Starts a monster's answer to a hit, when one lands on it. It finds who hit it (Enemy_FindAttacker) and keeps it; if
   the monster was holding someone (grab byte unkB36 1), it lets go and the attacker is told it is free (6). It works
   out whether the hit came from in front or behind (unkB37: 0 front, 1 behind), plays the hit's effect for the kind of
   hit (gHitEffects), and when the hit did damage clears the attacker's frame count (Player_ClearFrameCounterD2C). Last
   it runs the hit answer for the monster's variant (D_00720258) and gives back that answer.
   Called from Enemy18_Update (still in assembly), this family's per-frame update.
   In: a, the monster. Out: the variant's answer.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u8 Enemy_OnHit(ActorF2 *a) {
    HeldTable table;
    ActorF2 *held;
    s32 angle;

    table = D_00720258;
    held = Enemy_FindAttacker(a);
    a->unk11C = (s32)held;
    if (a->unkB36 == 1) {
        a->unkB36 = 0;
        held->unkB36 = 6;
    }
    angle = (s16)Geom_HeadingTo(a->pos, held->pos);
    a->unkB37 = (u32)(u16)((u16)(angle - a->rot[1]) + 0x4000) >> 15;
    gHitEffects[a->hitKind](a, 0x12, angle);
    if (a->damage > 0) {
        Player_ClearFrameCounterD2C(held);
    }
    return table.fn[a->unk5](a, held);
}

/* Starts a monster's animation from frame start, with a smooth change (blend, in animation frames) that depends on the
   animation it leaves and the one it starts: 20 into or out of motion 0x1F and out of 0x19; none out of 0x18, 0xA or
   0xB; 10 into motions 6 to 9 and 0x1C (these two also put two marks on the main animation: 2 and 0x80, what they do is
   not known yet); 10 in action 1; otherwise none. When that animation already plays, it only moves it on one frame.
   Many of this family's steps call it.
   In: a, the monster; motion, the animation; start, its first frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 current = a->motion;

    if (current != motion) {
        if (current == 0x1F || motion == 0x1F || current == 0x19) {
            blend = 20.0f;
        } else if (current == 0x18 || current == 0xA || current == 0xB) {
            blend = 0.0f;
        } else if (motion >= 6 && motion < 0xA) {
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(a);
            blend = 10.0f;
        } else if (motion == 0x1C) {
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(a);
            blend = 10.0f;
        } else if (a->act[0] == 1) {
            blend = 10.0f;
        }
        Enemy_StartMotionF2(a, (s16)motion, start, blend);
        return;
    }
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
}

/* Finds which of three lines across the fight room the monster stands nearest: lines at fixed depths (z, in
   D_007201F8), counted only within 1000 game units. When it finds one and out is given, it fills out with that line's
   point at x 11488 (11488, -2700, the line's z).
   In: a, the monster; out, NULL or three numbers to fill. Out: the line's number (0 to 2), or -1 for none.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 Boss_NearestMarkerLine(ActorF2 *a, f32 *out) {
    s8 best;
    f32 bestDist;
    f32 dist;
    s32 i;

    best = -1;
    bestDist = 1000.0f;
    for (i = 0; i < 3; i++) {
        dist = flAbs(a->pos[2] - D_007201F8[i]);
        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        }
    }
    if (best >= 0 && out != NULL) {
        out[0] = 0x2CE0;
        out[1] = -0xA8C;
        out[2] = D_007201F8[best];
    }
    return best;
}

/* Picks a move along one of the three lines, when this machine runs the room and the monster's charge wait (unkD28) is
   over. It notes the line it is nearest (Boss_NearestMarkerLine) and starts action 1 with step 0xC or 0xB, and a way
   (act[3]) that sends it to another line: line 0 step 0xC way 1; line 1 step 0xB way 0 or step 0xC way 2 at random;
   line 2 step 0xB way 1. The player sees the monster set off along the room.
   In: a, the monster. Out: 1 when it picked a move, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 Boss_PickLineAttack(ActorF2 *a) {
    ActorAltF2 *alt = (ActorAltF2 *)a;

    if (gGamePlayerNo[0] == get_first_room_owner(a->room)) {
        if (alt->unkD28 <= 0) {
            alt->unkBBB = Boss_NearestMarkerLine(a, NULL);
            a->act[0] = 1;
            switch (alt->unkBBB) {
            case 0:
                a->act[1] = 0xC;
                a->act[3] = 1;
                break;
            case 1:
                if (random_number(1) & 1) {
                    a->act[1] = 0xB;
                    a->act[3] = 0;
                } else {
                    a->act[1] = 0xC;
                    a->act[3] = 2;
                }
                break;
            case 2:
                a->act[1] = 0xB;
                a->act[3] = 1;
                break;
            }
            return 1;
        }
    }
    return 0;
}

/* Hides a monster (not variant 2) in a room already cleared: in the Showdown scenarios (1 to 3) when the room's event
   flag (bank 6, flag number = room number) is up, and in the Underbelly's room 0x20 while camera 3 is in use
   (gRoomCamerasCurrent). Called from Enemy18_Update (still in assembly), this family's per-frame update.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_HideIfRoomDone(ActorF2 *a) {
    u16 scenario;
    u16 id;
    u32 word;

    if (a->unk5 != 2) {
        scenario = gOptions.scenario;
        if (scenario >= 0x15 && scenario < 0x18) {
            id = gOptions.room;
            word = gWorldState.flagBanks[6][id >> 5];
            if (word & (1 << (id & 0x1F))) {
                a->visible = 0; /* not drawn */
            }
        } else if (scenario == 0xA && gOptions.room == 0x20 && gRoomCamerasCurrent == 3) {
            a->visible = 0; /* not drawn */
        }
    }
}

/* Plays a monster's sound when its animation passes frame: sound number base plus 16 for each variant (variant byte
   unk5), plus a random 0 to count - 1 when count is 2 or more, from the monster's place. Its steps call it
   (func_0065BE00, func_0065C450); the player hears its cry or step.
   In: frame, the animation frame; a, the monster; base, the first sound; count, how many to pick from; speed, the
   animation's speed. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_VariantSoundAtFrame(s32 frame, ActorF2 *a, s32 base, s32 count, f32 speed) {
    s32 sound;

    if (Motion_PassesFrame(a, 0, (f32)frame, speed) != 0) {
        sound = base + a->unk5 * 0x10;
        if (count > 1) {
            sound += random_number(1) % count;
        }
        request_spatial_actor_sound_bank12(a, sound, 0);
    }
}

/* Online: frees the claims held by players who are gone. A claim is a lock that lets only one player at a time use a
   thing (a door, a choice) online. Each of the 16 claims held by a character out of the game (offline) or a player who
   has left the session (online) gets no holder (0xFF) and no stamp (-1), and the others are told
   (route_claim_slot_owner_timer_update). It runs only while a session is up (and in session sub-modes 1 and 2). Nothing
   in the C or the call lists calls it by name yet (probably through a table not yet found).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Session_ReleaseGoneSlots(void) {
    s32 i;

    if (is_session_submode_1_or_2() != 0 && is_session_up() != 0) {
        if (is_session_offline() == 1) {
            for (i = 0; i < 16; i++) {
                if (gWorldState.claimHolder[i] != 0xFF
                    && Char_IsOutOfGame((ActorF2 *)(gPlayers + gWorldState.claimHolder[i] * 0x1100), 0) != 0) {
                    gWorldState.claimHolder[i] = 0xFF;
                    gWorldState.claimStamp[i] = -1;
                    route_claim_slot_owner_timer_update(i, 0xFF, 0, -1);
                }
            }
            return;
        }
        for (i = 0; i < 16; i++) {
            if (gWorldState.claimHolder[i] != 0xFF && is_player_in_session(gWorldState.claimHolder[i]) == 0) {
                gWorldState.claimHolder[i] = 0xFF;
                gWorldState.claimStamp[i] = -1;
                route_claim_slot_owner_timer_update(i, 0xFF, 0, -1);
            }
        }
    }
}

/* A zombie's walk back to a point it keeps (goal, at 0xD84), once a frame (second half of the step pair D_00249D88,
   after Zombie_ReturnHomeStart). The player sees it walk away to that spot. It plays its animation, turns toward the
   point, and when it is within 50 game units it goes back to the action it had before (Enemy_SaveOldActionAndEnd); if
   it can attack its target meanwhile (f2_func_00687AD0), that takes over instead.
   In: a, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WalkToGoal(ActorF2 *a) {
    *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorGoalF2 *)a)->goal;
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0 && Enemy_IsPointWithinRange(a->unkC60, a->pos, 50.0f) != 0) {
        Enemy_SaveOldActionAndEnd(a);
    }
}

/* A zombie's slow chase, once a frame (second half of the step pair D_00249DB8, after Zombie_WalkAfterTargetStart). The
   player sees it walk after its target. It plays its walk at its speed, keeps its goal on the target
   (Enemy_UpdateChaseGoal) and turns toward it at a quarter of its turn speed. Once its first wait (timer0, frames) is
   over it may attack (f2_func_00687AD0); until then the wait counts down. It stops chasing and goes back to action 1,
   step 0 when it is no longer set to chase (enemyFlags 0x800 gone), and ends the chase when its time (timer1, frames)
   runs out.
   In: a, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ChaseTarget(ActorF2 *a) {
    s16 left;

    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks(a, gEnemySpeedsColumn1[((ActorAltF2 *)a)->unkBB9].speed);
    Enemy_UpdateChaseGoal(a, 1);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6 / 4);
    if (a->timer0 <= 0) {
        if (f2_func_00687AD0(a) != 0) {
            return;
        }
    } else {
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            a->timer0 = 0;
        }
    }
    if (!(a->enemyFlags & 0x800)) {
        Enemy_EnterAction(a, 1, 0);
        return;
    }
    left = a->timer1 - 1;
    a->timer1 = left;
    if (left <= 0) {
        Enemy_EndAction(a);
    }
}

/* Online: the same glide as Enemy_SlideToSavedPos10 for a zombie (step 0x25 of gZombieMoveSteps), over 20 frames (two
   thirds of a second). It walks (motion 2) when the place is near, and runs (motion 3) when it is far (slideRun: over
   200 game units).
   In: a, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SlideToSavedPos20(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        if (a->unkCE2 != 0) {
            Zombie_SetMotionBlend(a, 3, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            Zombie_SetMotionBlend(a, 2, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* A zombie holding the player it grabbed (piece 3 of the grab Zombie_FirstGrabConnect starts; step table D_00726A60,
   entry 3), once a frame. The same as Zombie_SecondGrabHold. The player sees the zombie hang on while they struggle. It
   keeps the zombie at its place beside the player and follows the player's struggle (grab byte unkB36): 5, the player
   threw it off (action 3, step 5); 3, it turns to face the player (motion 0x28); 4 or 6, it lets go (piece 6, motion
   0x20). Otherwise its two hold animations (0x1E and 0x1F) take turns until its count (timer1) runs out; then it lets
   go and tells the player (0x63).
   In: a, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_HoldTarget(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726A48;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->timer2 = 0x8A;
        a->timer1 = 0;
    } else if (a->unkB36 == 3) {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 0x28, 0);
        a->rot[1] = a->rot[1] + (s16)Enemy_GetTargetAngle(a, target);
    } else if (a->unkB36 == 4 || a->unkB36 == 6) {
        a->act[2] = 6;
        Zombie_SetMotionBlend(a, 0x20, 0);
    } else if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            a->act[2] = 6;
            Zombie_SetMotionBlend(a, 0x20, 0);
            target->unkB36 = 0x63;
        } else {
            if (a->timer1 & 1) {
                Zombie_SetMotionBlend(a, 0x1E, 0);
            } else {
                Zombie_SetMotionBlend(a, 0x1F, 0);
            }
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
    }
}

/* Online: the same glide as Enemy_SlideToSavedPos10 for a crow (step 0xD of the crow's table D_0074EC50), over 20
   frames (two thirds of a second), with motion 7 from its frame 20.
   In: a, the crow. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SlideToSavedPos20B(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        Enemy_SetMotion((Thing *)a, 7, 20.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* A crow's fall (step 6 of the crow's table D_0074ECB0), once a frame. The player sees it play three animations in turn
   (motions 0x11, 0x14, 0x17). Then it goes to action 4, step 1 when its group comes back (gEnemySets respawn 1), else
   action 4, step 0.
   In: a, the crow. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ThreePartMotion(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 0x11, 0.0f);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Enemy_SetMotion((Thing *)a, 0x14, 0.0f);
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Enemy_SetMotion((Thing *)a, 0x17, 0.0f);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (gEnemySets[a->set].respawn == 1) {
                Enemy_EnterActionStep(a, 4, 1);
            } else {
                Enemy_EnterActionStep(a, 4, 0);
            }
        }
        break;
    }
}

/* One action of a File 2 monster that walks between rooms (entry 5 of the action table D_0074FF30; its steps are in
   D_0074FF70, and func_00702220 is a copy of Thanatos's move picker). Once a frame it runs the current step, but first,
   while it is free to pick (unkD6B 0) and finds a target (Enemy_PickTarget, with 250 as the interest a target must
   hold), it decides: with the target within 150 game units and half a turn of its view (Enemy_NoticeBrainTargetA),
   Enemy41_PickCloseAttack may start an attack; else it picks one of sixteen moves at random (func_00702220).
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_UpdateBrain(ActorF2 *a) {
    if (a->unkD6B == 0 && Enemy_PickTarget(a, 0xFA) != 0) {
        if (Enemy_NoticeBrainTargetA(a, 0x8000, 150.0f) != 0) {
            if (Enemy41_PickCloseAttack(a) != 0) {
                return;
            }
        } else {
            func_00702220(a);
            return;
        }
    }
    D_0074FF70[a->act[1]](a);
}

/* Checks whether a monster would notice any player if it turned round: it turns itself half a turn for the test, keeps
   the position of its kept target (D_24B2C4) as its goal, and asks for each of the four players whether it notices them
   within 500 game units (Enemy_NoticesIfRunHere), then turns back. Called by Enemy_ChaseOrPickStepA (still in
   assembly).
   In: a, the monster. Out: the first player's number (0 to 3), or -1 for none.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 Enemy_FindPlayerInSight(ActorF2 *a) {
    u8 *p = gPlayers;

    a->rot[1] ^= -0x8000;
    *(Vec3 *)a->unkC60 = *(Vec3 *)D_24B2C4->pos;
    for (D_24B2D0 = 0; D_24B2D0 < 4; D_24B2D0++) {
        if (Enemy_NoticesIfRunHere(a, p, 0x1554, 0xE, 500.0f)) {
            a->rot[1] ^= -0x8000;
            return D_24B2D0;
        }
        p += 0x1100;
    }
    a->rot[1] ^= -0x8000;
    return -1;
}

/* Online: the same glide as Enemy_SlideToSavedPos10, over 10 frames, for the monster whose steps are D_0074FF70 (entry
   0xA of D_0074FF30), with motion 5 blended over 10 frames (Enemy41_StartMotion).
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SlideToSavedPos10B(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        Enemy41_StartMotion(a, 5, 0, 0.0f, 10.0f);
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Online: the same glide as Enemy_SlideToSavedPos10, over 10 frames, for another monster (entry 0xA of D_00750110): it
   runs (motion 4) when the place is far and walks (motion 3) when near, unless motion 0x6E or 0x6F already plays, which
   it only moves on.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SlideToSavedPos10C(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 10;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        switch (a->unk1F2) {
        case 0x6E:
        case 0x6F:
            Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
            break;
        default:
            if (a->unkCE2 != 0) {
                Enemy41_StartMotionB(a, 4, 0, 0.0f, 10.0f);
            } else {
                Enemy41_StartMotionB(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Online: the same glide as Enemy_SlideToSavedPos10, over 20 frames (two thirds of a second), for another monster
   (entry 8 of D_007507F0); its own motion routines (Enemy44_PickMotion and Enemy44_AdvanceMotions) start and play the
   animation.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SlideToSavedPos20C(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        Enemy44_PickMotion(a, 0, 0);
        break;
    case 1:
        Enemy44_AdvanceMotions((Thing *)a, 1.0f);
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}
