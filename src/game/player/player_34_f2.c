/* FILE 2 ONLY | game > player > player_34_f2.c */
/* File 2's pieces of characters and monsters, not yet sorted: a character's lift, door and water steps (action 1), the
   monster state runners and death steps of several kinds, slides back to a saved place, a boss's line attacks in the
   Underbelly, hit answers, motion blends, and freeing claim slots of players who are gone.

   A character or monster runs one action at a time (act[0]), a step of it (act[1]) and pieces of the step (act[2]).
   Distances and places are in game units; frames at 30 a second (gOptionsHalfRate set; 60 only in
   File 2's COLLECTION).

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
void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
s32 Enemy_PickTarget(ActorF2 *a, s32 range);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);

/*
   Code note (match): an identity inline, so that the divisor is read first, as in the original. Called by
   Caterpillar_GlideToSentPose, Char_GetTurnStepTo, Enemy_SlideToSavedPos10, Enemy_SlideToSavedPos10B,
   Enemy_SlideToSavedPos10C and others.
   Name: worked out from what it does.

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

/* Resets an actor's per-room state when it changes rooms: clears its flags and speed, clears its twelve motion layers,
   clears the link words at 0xCF0 to 0xCF8 and the transition flags, then enters the room the way the session mode
   calls for (Player_RoomStartOwn or Char_PlaceInNewRoom) and tells the session. Called by Players_RoomStart.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_ResetForRoomChange(ActorF2 *a) {
    u32 i;

    if (a->active != 0) {
        a->unkBB8 &= 0xFDFFFFFF;
        a->unkD36 = 0;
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

/* A player's step: piece 0 enters state 0x1A (byte 0x54B) and falls into step 1, which starts motion 0x205D, blending
   over 6 frames unless it comes from motion 0x205C. When the motion has ended, step 3 asks Zone_CheckLiftFloor with 0:
   on 1 it plays on from step 2, otherwise it goes to action 1 step 0x34. Runs from table jtbl_006DED10[0xf].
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

/* The same steps as Player_LiftEnterUp with motion 0x205E, asking Zone_CheckLiftFloor with 1. Runs from table
   jtbl_006DED10[0x10].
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

/* A step: piece 0 enters state 0xD, piece 1 starts motion 0x204B and starts adding up the root motion's x, piece 2
   adds each frame's move until the sum reaches 120 and starts motion 0x2024, step 3 waits for the animation and ends
   through Job_SendOwnKind4ToStep5F2, and step 0xFF restarts the action with motion 0x2050 (for the local player it
   also drops the stick direction kept over a camera cut). Runs from table jtbl_006DED10[0x1b].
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

/* The step for entering a door: piece 0 enters state 0xB, requests the room owner when the actor has the byte at
   0xABA, remembers the door spot from the actor's members and steps toward it; later steps keep stepping, start motion
   0x2053 and run the animation (setting flag 0x10000 on the event frame), start the color fade, and step 4 either
   restarts the action (type 1) or runs the admitted cross-room action. Runs from table jtbl_006DED10[0x2b].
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

/* A step: piece 0 refreshes the actor's class, moves it to its saved position and starts the effect, piece 1 starts
   motion 0x205D or 0x205E by the action step and remembers the distance at 0xACC, step 2 counts the distance down by
   the speed at 0x4E8 and, when spent, restarts the action 1 step 0x34 and sends the state message. Runs from table
   jtbl_006DED10[0x45], jtbl_006DED10[0x5c].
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

/* A player's step: starts motion 0x205F (blending over 6 frames, or at once from motion 0x205C) and then plays it at
   the speed at 0xBC0. Runs from table jtbl_006DED10[0x34].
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

/* A step: pieces 0 and 1 pick the motion by the action's step (0x48 or 0x49, the second possibly swapped for the value
   at 0xFF2 and with a random wait of 5 to 14), set the bytes at 0xCE8 and 0xCE9 and start the motion; step 2 runs the
   animation, then either counts the byte at 0xFD4 up or counts the wait down and returns to step 1. Runs from table
   jtbl_006DED10[0x48], jtbl_006DED10[0x49].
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

/* Action handler of a player going to a door: piece 0 keeps the spot at 0xABC and the heading at 0xAC8 and starts
   walking there, and steps go on until the player has arrived. Then motion 0x1016 plays and action 1 step 0x4A
   follows. Runs from table jtbl_006DED10[0x56].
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

/* The step for leaving a door: on a motion change it restarts the action 1 step 0x4A; otherwise piece 0 remembers the
   door spot from the actor's members and steps toward it, later steps keep stepping, then start motion 0x1017 and wait
   for it, and step 0xFF restarts the action with motion 0x2050. Runs from table jtbl_006DED10[0x57].
   Name: worked out from what it does.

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

/* The step for a door jump: piece 0 remembers the door spot and steps toward it; later steps start motion 0x1018, wait
   for it, fall until the actor reaches the floor, start motion 0x1019 with the surface effects and wait again before
   restarting the actor at action 1 step 0x4A. Runs from table jtbl_006DED10[0x58].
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

/* A step: picks the motion from the table D_00728F40 by the byte at 0xBB3 and the actor's condition (column 3 while
   flag 8 is set), starts it and waits for the animation; the motion 0x2050 or the end of the animation restarts the
   action at step 1. Runs from table jtbl_006DED10[0x62].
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

/* A step: piece 0 enters state 0x80 and clears the speed vector, piece 1 starts the motion reference D_0071E018; piece
   2 jumps to step 3 (motion 0x307B) when the flag at 0x116 is set and restarts the action when the animation ends;
   step 4 does the same after motion 0x307B. Runs from table D_0071FFB0[0xf], D_0071FFB0[0x10].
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

/* Start of an actor that belongs to an enemy of kind 0x40: builds its matrix, hides it, sets its defaults and takes
   the first active enemy of that kind as its target. Without one, or when that enemy's set has flag 1, it goes
   straight to action 3. Runs from table D_00720090[0x0].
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

/* Moves the actor by its speed at 0x4E4, turned by its rotation, with only the height kept and scaled by 0xC58, times
   the factor at 0xF0. Called by Actor_UpdateByTable.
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

/* Counts the visible enemies of kind 0x3F that are in action 2, for an actor whose variant byte at 5 is 2; 0 for any
   other. Called by Enemy_WakeUp.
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

/* The step that slides the actor to a saved place: piece 0 divides the move at 0xCC8 and the turn by 10 frames and
   starts motion 2; piece 1 applies them each frame and then puts back the saved position, heading, action and timers.
   Runs from table f2_D_00720130[0xe].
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

/* State dispatcher: on the first step it shows the enemy at its type's size and sets its collision mask and its value
   from D_00720940; every frame it runs the handler for its step from D_00720170. Runs from table D_00720110[0x2].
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
    D_00720170[a->act[1]](a);
}

/* The same state dispatcher for the state with the handlers at D_00720190; every frame it also raises flag 0x10 of the
   enemy's set and sets byte 0x32 to 0xFF once its health is gone. Runs from table D_00720110[0x3].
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
    D_00720190[a->act[1]](a);
}

/* The same state dispatcher for the state with the handlers at D_007201B0; it sets byte 0x32 to 0xFF once the health
   is gone and only sizes the enemy in steps 0 to 3. Runs from table D_00720110[0x4].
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
    D_007201B0[a->act[1]](a);
}

/* A dead monster's step: piece 0 clears its health and starts motion 0x13, turning it round when it came from motion
   0x18; piece 1 starts motion 0x14 (variant 0) or 0x15 when the timer has counted enough passes; step 2 plays that out
   and goes to state 4 step 3. Runs from table D_007201B0[0x2].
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

/* A step: piece 0 clears the actor's health, marks its enemy set and, in room 0xA variant 0x20, puts the actor at its
   fixed spot and raises event flag 0x2E if we own the room; step 1 waits for the animation and raises event flag 0x2F
   if we own the room; step 2 runs the animation; step 5 repeats the placement and starts motion 0x16 at frame 350.
   Runs from table D_007201B0[0x4].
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

/* A step: piece 0 shows the actor, restores its full health, sends the action record and, when Enemy18_ClingToWall
   accepts, starts motion 0xA, otherwise it skips to step 0xFF; step 1 waits for the animation, drops the actor 150
   units (times its scale) and starts motion 2; piece 2 starts motion 0xB when the actor has fallen to within 116 units
   (times its scale) of the floor; step 3 sends the record and hands over to Enemy_PickNextAction; every call copies
   the position into the matrix. Runs from table D_007201D0[0x1].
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

/* Picks the enemy's next action: remembers the current action and step, clears the phases, runs the chooser for its
   variant (byte 5) and arms its timers. Called by Enemy_FollowRoute, Enemy_Reappear, Enemy_Revive, func_00654A80,
   hand_actor_over_to_target.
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

/* Picks the enemy's next state: 1 step 0xD while it is more than 50 short of the x limit 11488, 2 step 5 when the
   player passes the interaction test, 2 step 6 when the timer at 0xD26 is spent and the target is closer than the
   distance at 0xBD8, and otherwise what Boss_PickLineAttack picks or 1 step 3. An enemy that is not ours to run takes
   1 step 3 instead of state 2. Runs from table D_00720210[0x10].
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

/* Starts the answer to a hit: remembers the player the enemy holds, passes a pending 1 at 0xB36 on to that player as
   6, works out which side the player is on, runs the hit kind's handler (byte 0x141) and returns what the handler for
   its variant (byte 5) returns.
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

/* Starts the given motion on the actor with the given start frame and a blend picked by the motion it comes from and
   goes to (20 into or out of 0x1F or from 0x19, none out of 0x18, 0xA or 0xB, otherwise 10 for motions 6 to 9 and 0x1C
   or when its first state byte is 1); when the motion is already playing it just plays the animation. Called by
   Boss_DeathUnderbelly, Boss_PlayMoveClamped, Enemy_ChargeToLimit, Enemy_ChaseGoal, Enemy_DeathCollapse and others.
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

/* Finds which of the three z positions in D_007201F8 is nearest to the actor, within 1000. When there is one and `out`
   is given, fills it with (11488, -2700, that z). Returns its number, or -1. Called by Boss_PickLineAttack,
   Boss_PlayMoveClamped.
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

/* When the room is ours to run and the timer at 0xD28 is spent, notes which of the three z positions the enemy is
   nearest to and picks action 1 step 0xB or 0xC with a variant for the way to go from there. Returns 1 when it did,
   otherwise 0. Called by Boss_ChooseNextAction, func_00658BA0.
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

/* Hides the actor, unless its variant byte at 5 is 2: while Options.scenario is 0x15 to 0x17 and the event flag
   numbered like the current room is set, and in room 0x20 while Options.scenario is 0xA and the byte at 0x3B31D5 is 3.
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

/* Plays a sound once the actor's motion crosses `frame`: the base number plus 16 times the actor's variant (byte 5),
   plus a random offset below `count` when that is 2 or more. Called by func_0065BE00, func_0065C450.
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

/* Frees the claim slots whose owner is gone: offline a character that is out of the game, online one that has left the
   session. The slot's owner becomes 0xFF, its timer -1, and the others are told.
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

/* Walks the actor toward the point at 0xD84 and picks its next action when it is within 50 of it.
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

/* Step of a slow chase: plays its motion, keeps its goal and turns toward it at a quarter of the turn limit. Once the
   timer at 0xC is spent f2_func_00687AD0 may take over. It goes to state 1 step 0 when flag 0x800 at 0xCB0 is gone and
   picks the next action when the timer at 0xE runs out.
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

/* The same steps as Enemy_SlideToSavedPos10 over 20 frames, starting motion 3 when byte 0xCE2 says the place is far
   and motion 2 when it is near. Runs from table gZombieMoveSteps[0x25].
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

/* The same grab step as Zombie_SecondGrabHold, for the grab that Zombie_FirstGrabConnect (zombie/substeps_f2.c)
   starts. Runs from table D_00726A60[0x3].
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

/* The same steps as Enemy_SlideToSavedPos10 over 20 frames, starting motion 7 through Enemy_SetMotion. Runs from table
   D_0074EC50[0xd].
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

/* The step of a fall: plays motions 0x11, 0x14 and 0x17 in turn and then goes to action 4, step 1 when its set's
   respawn byte is 1 (it comes back) and step 0 otherwise. Runs from table D_0074ECB0[0x6].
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

/* Runs the handler for the actor's current step, unless byte 0xD6B is 0 and it can pick a target: then
   Enemy41_PickCloseAttack may start the next action when Enemy_NoticeBrainTargetA accepts the target within 150, and
   func_00702220 starts it when not.
   Runs from table D_0074FF30[0x5].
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

/* Looks behind the actor: takes the position of the player at D_24B2C4 as its goal (0xC60) and returns the number of
   the first of the four players that the actor, turned round for the test, notices within 500 units; -1 when there is
   none.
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

/* The same steps as Enemy_SlideToSavedPos10, starting motion 5 through func_00701F10. Runs from table D_0074FF30[0xa].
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
        func_00701F10(a, 5, 0, 0.0f, 10.0f);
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

/* The same steps as Enemy_SlideToSavedPos10, starting motion 4 or 3 by byte 0xCE2 unless motion 0x6E or 0x6F already
   plays. Runs from table D_00750110[0xa].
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
                func_00708360(a, 4, 0, 0.0f, 10.0f);
            } else {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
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

/* The same steps as Enemy_SlideToSavedPos10 over 20 frames, with the motion routines Enemy44_PickMotion and
   Enemy44_AdvanceMotions.
   Runs from table D_007507F0[0x8].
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
