/* BOTH GAMES | game > player > player_action_one_steps.c */
/* Steps of action 1 (a character's normal moving about) that play set animations: lifts (steps 0xF, 0x10, 0x2D, 0x34,
   0x45), doors and door pushes, the kind-3-floor set's standing, turning and quick-turn steps (0x4A to 0x5A; water, as
   a good guess: movement/action_checks.c says why), drops, the change of look with condition (0x62), and the online
   messages for flag words and timed claims.

   Most steps here end by going back to standing ("idle": action 1, step 0). Frames: 60 a second, or 30 with the half
   rate on. Distances in game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "enums/condition.h"

typedef struct MotionSet MotionSet;
void Actor_StartMotionOnAllTracks(DrawObjFull *o, MotionSet *ms, s32 motion,
        f32 start, f32 blend);

/* Action one's base state again: idle motion 0x2050 (what the held and played motion states end in). */
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->motionKind = 0; \
    (o)->actionFlags &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    Actor_SetTrackRestartMarks(o)

#include "lift_zone.h"
#include "effect_parts.h"
#include "npc_script_f1.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_objects_decls.h"
#include "game_player_types.h"
#include "game_flow_flags_and_messages_decls.h"
#include "enemy_message_send_f1_decls.h"
#include "game_player_decls.h"
#include "player_action_one_steps_decls.h"
#include "world_state.h"

void Effect_RecordHeight(Actor *o);


void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void Net_RecvFlagMsg(u8 *m);

#ifdef VERSION_F2
#endif

/* Plays motion 0x205D, then waits on the lift floor check and moves to step 0x34 when the lift is not moving. It is
   action 1's step 0xF (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_LiftEnterA(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch ((u8)Zone_CheckLiftFloor(0, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        case 1:
            Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        break;
    }
}

/* Plays motion 0x205E, then waits on the lift floor check and moves to step 0x34 when the lift is not moving (the
   0x205D twin). It is action 1's step 0x10 (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_LiftEnterB(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch ((u8)Zone_CheckLiftFloor(1, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        case 1:
            Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        break;
    }
}

/* Walks the actor to its door spot, plays the door's own motion and starts the door model at its frame, then returns
   to idle. It is action 1's step 0x18 (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_UseDoor(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* What others see it doing: 0x38, "being moved to a spot (a door's, or one a script gives)". */
        o->motionKind = 0x38;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        o->status |= VER(0x10000, 0x2000000);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            o->motionKind = 0xA; /* what others see it doing: 0xA, "busy at a door" */
        }
        break;
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xA; /* what others see it doing: 0xA, "busy at a door" */
        *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + VER(0xC34, 0xC44));
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 4.0f);
        break;
    case 3:
        if (Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].frame[(u8)o->motionGroup],
                o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x10000, 0x2000000);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x204B until its root motion has moved 120 units sideways, then plays 0x2024 and returns to idle. It is
   action 1's step 0x1B (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step1b_root_distance(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->flags |= 0x40;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->status |= 0x20000000;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xD; /* what others see it doing: number 0xD (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->status |= 0x20000;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x204B, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->moveSum[0] = o->rootMove[0];
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        o->moveSum[0] += o->rootMove[0];
        if (!(flAbs(o->moveSum[0]) < 120.0f)) {
            o->act[2]++; /* on to the next piece */
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            Job_SendOwnKind4ToStep5(o);
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (is_locally_controlled_actor(o) == 1) {
            FIELD(o, u8, 0xFAA) = 0;
        }
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x204C, then returns the actor to its idle state when it ends. It is action 1's step 0x1C (File 1's
   step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step1c_motion204c(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xE; /* what others see it doing: number 0xE (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x204C, 0.0f, 3.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        if (o->motionTracks[0].frame >= 5.0f && o->motionTracks[0].frame < 42.0f) {
            o->moveFlags |= 4; /* for this frame: nothing can hit it */
        }
        break;
    }
}

/* Walks to the door spot, then plays the first two motions of one of three sets (0x203A, 0x203D or 0x2040 by act[3])
   and turns the actor round. It is action 1's step 0x1D (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_DoorPush(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xF; /* what others see it doing: number 0xF (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[3] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 0xA;
    case 0xA:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203A, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203D, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2040, 0.0f, 3.0f);
            break;
        }
        break;
    case 0xB:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 0xC:
        o->act[2] = 0x14;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->rot[1] += -0x8000;
        break;
    case 0x14:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    }
}

/* Plays the last motion of one of three sets (0x203C, 0x203F or 0x2042 by act[3]), then stops the actor and returns to
   idle. It is action 1's step 0x1E (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_step1e_motion_three(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionKind = 0xF; /* what others see it doing: number 0xF (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[3] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203C, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203F, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2042, 0.0f, 3.0f);
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Puts the actor on its stand point and heading, then holds the middle motion of one of three sets (0x203B, 0x203E or
   0x2041). It is action 1's step 0x39 (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_step39_anchor(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xF; /* what others see it doing: number 0xF (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[3] = 0;
        o->pos[0] = o->standPos[0];
        o->pos[2] = o->standPos[2];
        o->rot[1] = o->standHeading;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    }
}

/* Plays motion 0x204D, then returns the actor to its idle state when it ends. It is action 1's step 0x20 (File 1's
   step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step20_motion204d(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x11; /* what others see it doing: number 0x11 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x204D, 0.0f, 3.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_47_f2.c. */
/* Plays the list of motions of action 1 step 0x21 or 0x22, turning a remote player by the stored step meanwhile, then
   returns the character to idle. It is action 1's steps 0x21, 0x22 (File 1's step table D_006DED10 and File 2's
   jtbl_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_states21_22_motion(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
    case 1:
        o->act[2]++; /* on to the next piece */
        switch (o->act[1]) {
        case 0x21:
            o->motionKind = 0x12; /* what others see it doing: number 0x12 (not named yet) */
            FIELD(o, MotRec *, 0xB8C) = D_006DF0A0;
            break;
        case 0x22:
            o->motionKind = 0x13; /* what others see it doing: number 0x13 (not named yet) */
            FIELD(o, MotRec *, 0xB8C) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the record pointer
           is read through an integer address, so no register keeps it across the calls */
        Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xB8C))->motion, (*(MotRec **)((s32)o + 0xB8C))->start,
                (*(MotRec **)((s32)o + 0xB8C))->blend);
        FIELD(o, MotRec *, 0xB8C) += 1;
        if (o->kind != gGame.playerNo) {
            FIELD(o, s16, 0xC4E) = 0;
            o->timer0 = 0;
        }
        break;
    case 3:
        if (o->timer0 != 0) {
            o->timer0--;
            o->rot[1] += FIELD(o, s16, 0xC4E);
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            if ((*(MotRec **)((s32)o + 0xB8C))->motion == 0xFFFF) {
                o->act[2]++; /* on to the next piece */
            } else {
                Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xB8C))->motion,
                        (*(MotRec **)((s32)o + 0xB8C))->start, (*(MotRec **)((s32)o + 0xB8C))->blend);
                FIELD(o, MotRec *, 0xB8C) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x2057, then at the end of its animation plays motion 0x2051 and returns the actor to action 1. It is
   action 1's step 0x25 (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_step25_completion(DrawObjFull *o) {
    u8 cond = o->condition;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x15; /* what others see it doing: number 0x15 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x2057, 0.0f, 4.0f);
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        if (((s8 *)o->unk204)[13] & 0x40) {
            o->condition = CONDITION_FINE;
            Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
            o->condition = cond;
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
}

/* Puts the actor back at its saved spot and plays motion 0x2054, then returns to idle with a short guard time. It is
   action 1's step 0x2D (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_LiftRecover(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x10000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + 0xABC);
        Char_SaveStart(o); /* remember where it stands as this begins */
        start_actor_ce8_highbyte_increase(o, 0, gOptionsHalfRate[0] ? 0xF : 0x1E);
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->motionTracks[0].event & 0x40) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        } else {
            RETURN_TO_ACTION_ONE_IDLE(o, 0.0f);
        }
        break;
    }
}

/* Plays motion 0x205D (step 0x45) or 0x205E, using up the actor's walk distance by its root motion; at 0 it goes to
   step 0x34. It is action 1's steps 0x45, 0x5C (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_states45_5c_consume(DrawObjFull *o) {
    f32 left;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x10000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        start_actor_ce8_highbyte_increase(o, 0, gOptionsHalfRate[0] ? 0xF : 0x1E);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, (s16)(o->act[1] == 0x45 ? 0x205D : 0x205E), 0.0f, 6.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->moveSum[2] = o->walkOn;
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the first read at
           0xC48 as an integer address keeps the later store from sharing its base */
        left = o->moveSum[2] - flAbs(o->rootMove[1]);
        o->moveSum[2] = left;
        if (left <= 0.0f) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    }
}

/* Plays motion 0x2018, then returns the actor to its idle state when it ends. It is action 1's step 0x46 (File 1's
   step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step46_motion2018(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1D; /* what others see it doing: number 0x1D (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2018, 0.0f, 6.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x2017, then returns the actor to its idle state when it ends or passes frame 18. It is action 1's step
   0x31 (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_step31_motion2017(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x19; /* what others see it doing: number 0x19 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x2017, 0.0f, 10.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        if (!(o->motionTracks[0].frame < 18.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Starts motion 0x205F and holds it, ticking the animation. It is action 1's step 0x34 (File 1's step table
   D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step34_motion205f_hold(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x205F, 0.0f, 6.0f);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    }
}

/* Walks the actor to the grid slot it pushes, counts it onto the slot in session modes 1 and 2, and plays the slot's
   lift motion (0x202B or 0x2053). It is action 1's step 0x36 (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_LiftBoardOnline(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the first stores at
           0xABC and 0xAC4 as integer addresses, so the reads below do not share a base register */
        o->standPos[0] = o->pos[0];
        o->standPos[2] = o->pos[2];
        o->actionAskedArg = o->act[3];
        set_stand_position_beside_grid_slot(o, o->pushObject);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[3] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            if (is_session_submode_1_or_2() == 1) {
                o->act[2] = 2;
                o->timer0 = 0x12C;
            } else {
                o->act[2] = 4;
            }
        }
        break;
    case 2:
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, 0x2001, 0.0f, 6.0f);
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 4:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->status |= 0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(o->kind)) {
            Grid_IncrementCount(o->pushObject);
        }
        switch ((u32)Grid_GetLift(o->pushObject)) {
        case 100:
            o->motionSpeed = 1.0f; /* animations play at normal speed */
            Char_StartMotion(o, 0x202B, 0.0f, 0.0f);
            break;
        case 200:
            o->motionSpeed = 1.0f; /* animations play at normal speed */
            Char_StartMotion(o, 0x2053, 0.0f, 0.0f);
            break;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Takes the actor off its grid slot (counting it off in session modes 1 and 2), plays the slot's lift-down motion
   (0x202C or 0x2054) and returns to idle. It is action 1's step 0x37 (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_LiftLeaveOnline(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->rot[1] = (s16)o->act[3] << 8;
        o->act[2] = 2;
    case 2:
        o->act[2]++; /* on to the next piece */
        o->status &= ~0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(o->kind)) {
            Grid_DecrementCount(o->pushObject);
        }
        switch ((u32)Grid_GetLift(o->pushObject)) {
        case 100:
            o->motionSpeed = 1.0f; /* animations play at normal speed */
            Char_StartMotion(o, 0x202C, 0.0f, 0.0f);
            break;
        case 200:
            o->motionSpeed = 1.0f; /* animations play at normal speed */
            Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
            break;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
            o->pushObject = 0;
        }
        break;
    case 4:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* Plays the actor's motion-set 1 (step 0x48) or set 2 (step 0x49) motion on all tracks, counting each loop. It is
   action 1's steps 0x48, 0x49 (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_states48_49_direct(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x20; /* what others see it doing: number 0x20 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        switch (o->act[1]) {
        case 0x48:
            o->motionSource = 0;
            o->motionSourceArg = (u8)o->motionGroup != 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Actor_StartMotionOnAllTracks(o, o->motions[1], FIELD(o, s16, 0x522),
                    0.0f, 0.0f);
            break;
        case 0x49:
            o->motionSource = 0;
            o->motionSourceArg = 10;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Actor_StartMotionOnAllTracks(o, o->motions[2], FIELD(o, s16, 0x522),
                    0.0f, 0.0f);
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            if (o->motionTracks[0].restart == 0) {
                FIELD(o, u8, 0xFB8)++;
            }
        }
        break;
    }
}

/* Starts motion 0x1010 and holds it, ticking the animation. It is action 1's step 0x4A (File 1's step table D_006DED10
   and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_step4a_motion1010_hold(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, 0x1010, 0.0f, 30.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Turns the actor left (step 0x4B) or right (step 0x4C) at its turn speed while playing motion 0x1013 or 0x1014. It is
   action 1's steps 0x4B, 0x4C (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_TurnInPlace(DrawObjFull *o) {
    s16 motion;

    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[1]) {
    case 0x4B:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x4C:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        motion = o->act[1] == 0x4B ? 0x1013 : 0x1014;
        Char_StartMotion(o, motion, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Turns the actor at its turn speed (right for steps 0x53 and 0x54, left for 0x55) while playing motion 0x1012. It is
   action 1's steps 0x53, 0x54, 0x55 (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_states53_54_55(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[1]) {
    case 0x53:
        break;
    case 0x54:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    case 0x55:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
    case 1:
        o->motionKind = 0x23; /* what others see it doing: number 0x23 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->motion != 0x1012) {
            Char_StartMotion(o, 0x1012, 0.0f, 30.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Walks the actor to its door spot and plays motion 0x1016, then goes to step 0x4A. It is action 1's step 0x56 (File
   1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step56_door(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    o->moveFlags |= 0x17;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1016, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Walks the actor to its door spot (way 3) and plays motion 0x1017, then returns to idle. It is action 1's step 0x57
   (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step57_door3(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    o->moveFlags |= 0x17;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        Char_StepToDoorSpot(o, 3);
        break;
    default:
        if (Char_StepToDoorSpot(o, 3)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1017, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}


/* Walks to the door spot and plays a drop (motion 0x1018) until the actor reaches the floor, then lands with a
   footstep, a splash and motion 0x1019. It is action 1's step 0x58 (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step58_vertical(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    o->moveFlags |= 0x17;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        Effect_RecordHeight(&o->actor);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1018, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the first read at
           0x170 as an integer address keeps the later read from sharing its base */
        if (o->pos[1] + o->rootMove[1] <= o->floorY) {
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            o->pos[1] = o->floorY;
            o->act[2]++; /* on to the next piece */
            play_footstep_sound(o, 2);
        }
        break;
    case 4:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Eff_SpawnWaterSplash(o, 1);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Stops the actor and plays motion 0x101A with a short guard time, then goes to step 0x4A. It is action 1's step 0x59
   (File 1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_step59_motion101a(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->noHitTimer = gOptionsHalfRate[0] ? 5 : 10;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x101A, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Plays motion 0x101B, turns the actor round, plays 0x101C, then goes to step 0x4A. It is action 1's step 0x5A (File
   1's step table D_006DED10 and File 2's jtbl_006DED10).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_step5a_halfturn(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21; /* what others see it doing: number 0x21 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x101B, 0.0f, 20.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the halfturn adds the
           signed immediate. */
        o->rot[1] += -0x8000;
        Char_StartMotion(o, 0x101C, 0.0f, 0.0f);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Plays the motion that changes the actor's look from its last health condition to its present one (table D_006E77B0),
   or returns to idle. It is action 1's step 0x62 (File 1's step table D_006DED10).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_ConditionChangeMotion(DrawObjFull *o) {
    u8 cond = o->condition;
    u16 m;

    if (o->status & 8) {
        cond = 3;
    }
    o->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, flag 0x10 (not known yet) */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x29; /* what others see it doing: number 0x29 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        m = D_006E77B0[o->prevCondition][cond];
        if (m == 0x2050) {
            RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        } else {
            Char_StartMotion(o, (s16)m, 0.0f, 20.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}

/* A flag word change of gRoomState (row, bit, on, col) told to the others (online). Called by Door_SetLockedTold,
   FlagWord_ClearTold, FlagWord_SetTold.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col) {
    struct {
        u8 kind;
        u8 len;
        u8 unk2[2];
        u8 row;
        u8 bit;
        u8 on;
        u8 col;
        u8 pad[40];
    } m;

    if (is_session_submode_1_or_2() != 0) {
        m.kind = 1;
        m.len = 8;
        m.row = row;
        m.bit = bit;
        m.on = on;
        m.col = col;
        Session_SendMessage(5, &m, 0, 4);
    }
}

/* A flag message from another player (online): 0 an event flag, 1 a flag word, 2 / 3 a mark taken or given back (the
   server's word on it when we're it, is_session_up), 4 several flag words' values, 5 invalidate_registry_owner, 6 a
   room entry's byte, 7 Door_SetLockedAndBindPose, 9 Item_RunRemoteOperation, 10 a player's tables. Called by
   dispatch_received_gameplay_message, dispatch_single_gameplay_message, func_00821950, sync_host_sub.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* not matching: 105 instructions differ (original: 258) */
void Net_RecvFlagMsg(u8 *m) {
    s32 i;
    u8 *b;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    switch (m[0]) {
    case 0:
        if (m[6] != 0) {
            gEventFlagOwners[*(u16 *)&m[4]] = m[2] + 1;
            EvFlag_Set(*(u16 *)&m[4]);
            return;
        }
        EvFlag_Clear(*(u16 *)&m[4]);
        break;
    case 1:
        if (m[6] != 0) {
            FlagWord_Set(m[4], m[5], m[7]);
            if (m[7] == 2) {
                Switch_PlayByFlag(m[4], m[5]);
            }
        } else {
            FlagWord_Clear(m[4], m[5], m[7]);
        }
        break;
    case 2:
        b = m + 4;
        if (is_session_up() == 0) {
            break;
        }
        if (b[1] != 0) {
            if (gClaimHolders[b[0]] == 0xFF || gClaimHolders[b[0]] == m[2]) {
                gClaimHolders[b[0]] = m[2];
                D_0048AE50[b[0]] = *(s16 *)&b[2];
                route_claim_slot_owner_timer_update(b[0], m[2], 0, *(s16 *)&b[2]);
            } else {
                route_claim_slot_owner_timer_update(b[0], m[2], 1, *(s16 *)&b[2]);
            }
        } else if (gClaimHolders[b[0]] == m[2] && D_0048AE50[b[0]] == *(s16 *)&b[2]) {
            gClaimHolders[b[0]] = 0xFF;
            D_0048AE50[b[0]] = -1;
            route_claim_slot_owner_timer_update(b[0], 0xFF, 0, -1);
        }
        break;
    case 3:
        b = m + 4;
        if (m[6] != 0) {
            if (gGame.playerNo == b[1] && gClaimCounts[b[0]] == *(s16 *)&b[4]) {
                gClaimTimes[b[0]] = 0;
            }
        } else if (is_session_up() == 0) {
            if (gGame.playerNo == b[1] && gClaimCounts[b[0]] != *(s16 *)&b[4]) {
                Claim_RequestOrRelease(b[0], 0, 0);
                break;
            }
            gClaimHolders[b[0]] = b[1];
            D_0048AE50[b[0]] = *(s16 *)&b[4];
        }
        break;
    case 4:
        for (i = 0; i < m[4]; i++) {
            RoomCounter_Decrease(m[8 + i * 4], m[9 + i * 4], *(s16 *)&m[0xA + i * 4]);
        }
        break;
    case 5:
        if (is_session_up() != 0) {
            invalidate_registry_owner(m[2]);
        }
        break;
    case 6:
        gNetMsg[m[4]][0x5E] = m[5];
        break;
    case 7:
        Door_SetLockedAndBindPose(m[4], m[5], m[6]);
        break;
    case 9:
        Item_RunRemoteOperation(*(u16 *)&m[4], m[6], m[7], (f32 *)(m + 8));
        break;
    case 10:
        D_0048BE24[m[2]][m[5]] = m[4];
        D_0048BE28[m[2]][m[5]] = m[6];
        D_0048BE2C[m[2]][m[5]] = *(u16 *)&m[8];
        break;
    }
}
#endif

/* Mark i's state for us: 0 ours (online, only when its value is up to date), else 2 when gClaimTimes has it, 1 when
   not. Called by InteractionJob_WaitForClaim, Job_OfferClaimedChoice, Job_OfferItem135Use, Job_StepRoom18VisitGate,
   script_op_condition_predicate_equals_one and others.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 classify_timed_claim_slot_against_local(s32 i) {
    if (is_session_offline() == 1 || is_session_submode_1_or_2() == 0) {
        if (gGame.playerNo == gClaimHolders[i]) {
            return 0;
        }
    } else {
        if (gGame.playerNo == gClaimHolders[i] && gClaimCounts[i] == D_0048AE50[i]) {
            return 0;
        }
    }
    return gClaimTimes[i] == 0 ? 1 : 2;
}
