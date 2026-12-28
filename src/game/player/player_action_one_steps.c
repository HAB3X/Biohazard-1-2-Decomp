/* BOTH GAMES | game > player > player_action_one_steps.c */
/* Steps of action 1 (a character's normal moving about) that play set animations: lifts (steps 0xF, 0x10, 0x2D, 0x34,
   0x45), doors and door pushes, the kind-3-floor set's standing, turning and quick-turn steps (0x4A to 0x5A; water, as
   a good guess: movement/action_checks.c says why), drops, the change of look with condition (0x62), and the online
   messages for flag words and timed claims.

   Most steps here end by going back to standing ("idle": action 1, step 0). Frames: normal play runs at 30 frames a
   second (the half rate is on). A count written `gOptionsHalfRate[0] ? A : B` gives A frames at 30 a second and B,
   the same time, at 60 a second (only File 2's COLLECTION runs at 60); plain counts are frames at 30 a second.
   Animation frames are the animation's own frames. Distances in game units.
   "Motion 0x2050" and the like are animation numbers in the character's animation sets (0x2050 is standing).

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

/* Both games. */
static inline f32 State5f_Add(f32 a, f32 b) {
    return a + b;
}

/* Both games. */
static inline void State5f_VecAdd(Vec3 *a, const Vec3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void Effect_RecordHeight(Actor *o);


void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void Net_RecvFlagMsg(u8 *m);

#ifdef VERSION_F2
#endif

/* Action 1's step 0xF (File 1's step table D_006DED10): the character rides a lift going up. It plays the riding
   animation 0x205D and, each time it ends, asks the lift zone whether the character has reached the top
   (Zone_CheckLiftFloor with 0, "going up": 0 no lift there or the way blocked, 1 not there yet, 2 or 3 reached). Not
   there yet: the animation plays again. Otherwise it goes to step 0x34 (holding the arrival pose). Walls do not stop
   it, nothing can hit it and it casts no shadow. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 3 asks the lift.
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

/* Action 1's step 0x10 (File 1's step table D_006DED10): the same as step 0xF (Player_LiftEnterA) for a lift going
   down: the riding animation is 0x205E and the lift zone is asked about the bottom (Zone_CheckLiftFloor with 1). Runs
   every frame while the character is in the step.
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

/* Action 1's step 0x18 (both games' step tables): the character opens a door. It walks to the door's spot, then plays
   the opening animation this door uses (from the door table D_006E78F0, by the door's action), and at the frame the
   table gives for this character it starts the door model's own animation (the door swinging open,
   Actor_StartDoorModelProgram). Then it stands again. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 sets the door spot as its goal and takes the "walking through" status (status bit 0x10000, File
   2 0x2000000); others (1) walk to the spot; 2 puts it exactly at the spot (the place kept at 0xC34, File 2 0xC44)
   and starts the animation; 3 plays it and starts the door model; 0xFF drops the "walking through" status and
   stands.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_UseDoor(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->flags |= 0x10000; /* flag 0x10000, set every frame of the lift and door steps (not known yet) */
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
        o->status |= VER(0x10000, 0x2000000); /* the "walking through" status */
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
        /* exactly on the door spot (the place kept at 0xC34 of the character; 0xC44 in File 2) */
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

/* Action one, step 0x5F: plays the door-opening motion at the stand spot, offsets the character's position by the
   first root travel and applies the inverse scaled travel to the root and hip bones each frame until the motion ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_StepOpenDoorFromSpot(DrawObjFull *o) {
    f32 v[3];
    f32 d[3];
    Mat44 m;
    DoorModelAnim *ma;
    f32 *r;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Player_SetHealthClass(o);
        o->motionKind = 0xA;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptionsHalfRate[0] != 0 ? 0xF : 0x1E);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 0.0f);
        ma = (DoorModelAnim *)((u8 *)o->model + 0x820);
        *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        o->unk92 = o->standHeading;
        flCalcTransVelocity(0.0f, *(f32 *)((u8 *)o + 0x1E8), o->moveSum, ma->root);
        flmatInit((f32 *)&m);
        Mtx_SetAngles(0, o->unk92, 0, &m);
        flvecApplyMat33(v, o->moveSum, (f32 *)&m);
        State5f_VecAdd((Vec3 *)o->pos, (Vec3 *)v);
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        o->moveSum[0] *= -1.0f;
        o->moveSum[1] *= -1.0f;
        o->moveSum[2] *= -1.0f;
        ((Vec3 *)&d[0])->x = o->moveSum[0] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->y = o->moveSum[1] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->z = o->moveSum[2] * (1.0f / o->scale[1]);
        r = ma->bones;
        r[0x11C / 4] += d[0];
        r = ma->bones;
        r[0x120 / 4] += d[1];
        r = ma->bones;
        r[0x124 / 4] += d[2];
        r = ma->bones;
        r[0x70 / 4] += d[0];
        r = ma->bones;
        r[0x74 / 4] += d[1];
        r = ma->bones;
        r[0x78 / 4] += d[2];
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 1:
        if (Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].frame[(u8)o->motionGroup],
                o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        ma = (DoorModelAnim *)((u8 *)o->model + 0x820);
        o->moveSum[0] += *(f32 *)&o->unk4E4[0];
        o->moveSum[1] = State5f_Add(o->moveSum[1], *(f32 *)&o->unk4E4[1]);
        o->moveSum[2] = State5f_Add(o->moveSum[2], *(f32 *)&o->unk4E4[2]);
        ((Vec3 *)&d[0])->x = o->moveSum[0] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->y = o->moveSum[1] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->z = o->moveSum[2] * (1.0f / o->scale[1]);
        r = ma->bones;
        r[0x11C / 4] += d[0];
        r = ma->bones;
        r[0x120 / 4] += d[1];
        r = ma->bones;
        r[0x124 / 4] += d[2];
        r = ma->bones;
        r[0x70 / 4] += d[0];
        r = ma->bones;
        r[0x74 / 4] += d[1];
        r = ma->bones;
        r[0x78 / 4] += d[2];
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xFF:
        o->unk31[1] = gOptionsHalfRate[0] != 0 ? 0x1E : 0x3C;
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Action 1's step 0x1B (File 1's step table D_006DED10): the character plays animation 0x204B, which carries it
   sideways, until it has moved 120 game units across; then it plays animation 0x2024, tells the room job waiting for
   it (Job_SendOwnKind4ToStep5) and stands. What the move looks like in the game is not known yet. Walls do not stop it
   and nothing can hit it. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts 0x204B; 2 plays it and adds up its sideways
   move; 3 plays 0x2024, then the job is told; 0xFF clears one byte of our own character (0xFAA; not known yet) and
   stands.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Games: File 1 only.
   Versions: Japanese. */
void actor_action_one_step1b_root_distance(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    /* flag 0x40 and status bit 0x20000000, set every frame (what they do here is not known yet) */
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
        o->status |= 0x20000; /* status bit 0x20000, once (not known yet) */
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
            /* the move is over: move our player's room job (of kind 4) on to its step 5 */
            Job_SendOwnKind4ToStep5(o);
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* on our own machine, clear byte 0xFAA of the character (not known yet) */
        if (is_locally_controlled_actor(o) == 1) {
            FIELD(o, u8, CHR(0xFAA)) = 0;
        }
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Action 1's step 0x1C (File 1's step table D_006DED10): the character plays animation 0x204C once and then stands.
   Between its animation frames 5 and 42 nothing can hit it. What the move looks like in the game is not known yet.
   Runs every frame while the character is in the step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x1D (File 1's step table D_006DED10): the character walks to a door's spot and starts pushing the
   door: it plays the first animation of the push (0x203A), then turns round on the spot (a half turn) and holds the
   next one (0x203B). The step 0x1E plays the end. The code has three sets of these animations (0x203A to 0x203C,
   0x203D to 0x203F, 0x2040 to 0x2042) picked by act[3], but this step sets act[3] to 0 at its start, so only the first
   set plays here. What the push looks like in the game is not known yet. Runs every frame while the character is in
   the step.
   Pieces (act[2]): 0 sets the spot as its goal; others walk there; 1 runs on into 0xA (no break), which starts the
   first animation; 0xB plays it; 0xC turns round and starts the second; 0x14 holds it.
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
        o->rot[1] += -0x8000; /* a half turn (0x8000 of the full turn 0x10000) */
        break;
    case 0x14:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    }
}

/* Action 1's step 0x1E (both games' step tables): the end of the door push started by step 0x1D: the character plays
   the push's last animation (0x203C; the other two sets, 0x203F and 0x2042, never play because this step also sets
   act[3] to 0 at its start), then stands. Walls do not stop it and nothing can hit it. Runs every frame while the
   character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 0xFF stands.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x39 (both games' step tables): the character is put straight onto its door spot (standPos) and
   facing, and holds the middle animation of the door push (0x203B; as in step 0x1E, act[3] is set to 0 at the start,
   so 0x203E and 0x2041 never play). This is the push's held pose without the walk to the door; when the game uses it
   is not shown here. Runs every frame while the character is in the
   step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x20 (File 1's step table D_006DED10): the character plays animation 0x204D once (others see motion
   kind 0x11, not named yet) and then stands. What the move looks like in the game is not known yet. Walls do not stop
   it and nothing can hit it. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 to 2 run on into each other (no break) and start the animation; 3 plays it and then stands.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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
/* File 1's action 1, steps 0x21 and 0x22: the character plays a short list of animations one after another, then
   stands (File 2's own copy is in player_47_f2.c). Step 0x21 plays the list kept in D_006DF0A0 and step 0x22 the one
   in D_006DF0C0; each entry is an animation number with the frame to start at and how many frames to blend over, and
   the number 0xFFFF (65,535) marks the end of a list. While the first animation plays the character turns by a stored
   turn (at 0xC4E) while its timer (timer0) lasts; for a character another machine runs, the turn and timer start at
   0 here, so there it turns only if a message from its own machine sets them. Which moves of the game these are is
   not known yet. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 to 2 run on into each other (no break): set up, pick the list, start its first animation; 3
   plays it (and turns); 4 starts each next animation as the one before ends; 5 stands.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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
            FIELD(o, MotRec *, CHR(0xB8C)) = D_006DF0A0;
            break;
        case 0x22:
            o->motionKind = 0x13; /* what others see it doing: number 0x13 (not named yet) */
            FIELD(o, MotRec *, CHR(0xB8C)) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* match: (kept this way to rebuild the original exactly) the list's place is read again from the character
           each time, worked out by hand from its address, as the original does. */
        Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + CHR(0xB8C)))->motion,
                         (*(MotRec **)((s32)o + CHR(0xB8C)))->start,
                (*(MotRec **)((s32)o + CHR(0xB8C)))->blend);
        FIELD(o, MotRec *, CHR(0xB8C)) += 1;
        if (o->kind != gGame.playerNo) {
            FIELD(o, s16, CHR(0xC4E)) = 0;
            o->timer0 = 0;
        }
        break;
    case 3:
        if (o->timer0 != 0) {
            o->timer0--;
            o->rot[1] += FIELD(o, s16, CHR(0xC4E));
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            if ((*(MotRec **)((s32)o + CHR(0xB8C)))->motion == 0xFFFF) {
                o->act[2]++; /* on to the next piece */
            } else {
                Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + CHR(0xB8C)))->motion,
                        (*(MotRec **)((s32)o + CHR(0xB8C)))->start, (*(MotRec **)((s32)o + CHR(0xB8C)))->blend);
                FIELD(o, MotRec *, CHR(0xB8C)) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Action 1's step 0x25 (both games' step tables): the character plays animation 0x2057 (others see motion kind 0x15,
   not named yet) until the animation reaches the point its maker marked in it (an event mark, bit 0x40 of byte 13 of
   its animation record unk204), then blends into animation 0x2051 and is back in normal moving (action 1, step 0).
   The mark may come before the animation's end. 0x2051 is started as if the character were fine (its condition is set
   to fine just for that call and then put back), so the healthy version of it plays whatever its health. What the
   move looks like in the game is not known yet. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 to 2 run on into each other (no break) and start 0x2057; 3 plays it until the mark.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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
        /* the animation's event mark: start 0x2051 as a character in fine health, then put its condition back */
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

/* Action 1's step 0x2D (both games' step tables): the character is put back on its saved spot (standPos, kept at
   0xABC) and plays animation 0x2054, the same animation as climbing down from a room object 200 game units high (see
   Player_LiftLeaveOnline), then stands with one second in which nothing can hit it. It also fades one of its
   colour values up over half a second (start_actor_ce8_highbyte_increase: 15 frames at 30 a second, 30 at 60 a
   second). When the game uses this step is not shown here. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 works out its condition, takes the saved spot, starts the fade and runs on into 1 (no break); 1
   starts the animation; 2 plays it; 3 and 0xFF give the second without hits and stand.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_LiftRecover(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x10000; /* flag 0x10000, set every frame of the lift and door steps (not known yet) */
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
        *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + 0xABC); /* back on its saved spot (standPos) */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* fade one of its colour values up over half a second (15 frames at 30 a second) */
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

/* Action 1's steps 0x45 and 0x5C (File 1's step table D_006DED10): the character rides a lift a set distance: it
   plays the lift-riding animation (0x205D, going up, in step 0x45; 0x205E, going down, in 0x5C) and takes the
   animation's up-or-down move each frame off the distance it must go (walkOn). When that runs out it goes to step
   0x34 (holding the arrival pose) with one second in which nothing can hit it, and tells the other machines. It also
   fades one of its colour values up over half a second at the start. Walls do not stop it, nothing can hit it and it
   casts no shadow. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation and takes the distance; 2 plays
   it and counts the distance down.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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
        /* match: (kept this way to rebuild the original exactly) the distance left is read and stored by name here,
           which builds the same reads and stores as the original. */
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

/* Action 1's step 0x46 (File 1's step table D_006DED10): the character plays animation 0x2018 once (others see motion
   kind 0x1D, not named yet) and then stands. What the move looks like in the game is not known yet. Runs every frame
   while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 0xFF stands.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

#ifdef VERSION_F1
/* Action 1 sub-action 0x2E, a scripted pick-up: (0) plays the pick-up motion for its height (act[3]; 5 and over
   only wait), (1) until the frame it takes the item at, (2) waits for the scripted reaction (unkBD0) to clear,
   telling the others (online only our own player), (3-4) plays the rest of the motion, then stands.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StepHoldMotionUntilTold(DrawObjFull *o) {
    u8 cond = o->condition;

    if (o->status & 8) {
        cond = 3;
    }
    o->moveFlags |= 0xC;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xF0;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->act[3] > 4) {
            o->act[2] = 10;
            break;
        }
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], 0.0f, 10.0f);
        break;
    case 1:
        if (!(o->motionTracks[0].frame < D_006E76F0[(u8)o->motionGroup][cond][o->act[3]])) {
            o->act[2]++;
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    case 2:
        if (is_session_submode_1_or_2() == 1) {
            if (o->kind == gGame.playerNo && o->unkBD0 == 0) {
                o->act[2]++;
                Char_SendUpdate(o, 1);
            }
        } else if (o->unkBD0 == 0) {
            o->act[2]++;
            Char_SendUpdate(o, 1);
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], D_006E76F0[(u8)o->motionGroup][cond][o->act[3]], 10.0f);
    case 4:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 10:
        if (o->unkBD0 == 0) {
            o->act[2] = 0xFF;
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}
#endif

/* Action 1's step 0x31 (both games' step tables): the character plays the start of animation 0x2017 (others see
   motion kind 0x19, not named yet) and stands again once the animation reaches its 18th animation frame (or ends
   sooner). What the move looks like in the game is not known yet. An animation change ordered from outside stands it
   at once. Runs every frame while the character is in the step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x34 (File 1's step table D_006DED10): the end of a lift ride (steps 0xF, 0x10, 0x45 and 0x5C go
   here): the character plays animation 0x205F and keeps playing it, frame by frame, until something else changes its
   step. Walls do not stop it, nothing can hit it and it casts no shadow. Runs every
   frame while the character is in the step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x36 (File 1's step table D_006DED10): the character climbs up onto a room object (a box or the
   like that the player can push, kept on the room's floor grid; pushObject says which). It walks to the spot beside
   the object (set_stand_position_beside_grid_slot), then plays the climb for the object's height: animation 0x202B for
   100 game units, 0x2053 for 200 (Grid_GetLift). It takes status bit 0x4000 (on top of an object). Online, when the
   character's player is not the one whose machine runs the room, the character is also counted onto the object
   (Grid_IncrementCount). Then it stands.
   Offline it goes from the walk straight to the climb (piece 4). Online it first goes to piece 2, which plays
   animation 0x2001 and holds it with a count of 300 frames (timer0 = 0x12C, 10 seconds at 30 a second) that this
   step does not use: it waits there until something else (the answer from the other machines, as a good guess) sends
   it on to piece 4; that is not shown here. Runs every frame while the character is in the step.
   Name: worked out from what it does. The name says "lift"; the code climbs onto a room object (the object lifts the
   character), and it is listed for a rename.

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
        /* match: (kept this way to rebuild the original exactly) the first two stores are written by name here,
           which builds the same stores as the original. */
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

/* Action 1's step 0x37 (File 1's step table D_006DED10): the character climbs down from the room object it stands on
   (pushObject). It faces the way act[3] gives (its high byte is the heading), drops the "on top of an object" status
   (bit 0x4000), online is counted off the object when its player's machine does not run the room (Grid_DecrementCount),
   plays the climb down for the object's height (animation 0x202C for 100 game units, 0x2054 for 200) and stands.
   Runs every frame while the character is in the step.
   Name: worked out from what it does. The name says "lift"; it is listed for a rename.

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
        o->rot[1] = (s16)o->act[3] << 8; /* face the way act[3] gives (it holds the heading's high byte) */
        o->act[2] = 2;
    case 2:
        o->act[2]++; /* on to the next piece */
        o->status &= ~0x4000; /* no longer on top of an object */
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

/* Action 1's steps 0x48 and 0x49 (File 1's step table D_006DED10): the character plays, on all its animation layers,
   the animation whose number is kept at 0x522 of the character (set by whoever sent it here), from its second
   animation set in step 0x48 or its third in step 0x49, over and over, and counts each time it plays through (the
   count at 0xFB8; what reads it is not known yet). Which moves these are is not known yet. Runs every frame while the
   character is in the step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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
            /* where its animation comes from: source 0, with 1 for any character but the first (motionGroup 0) */
            o->motionSource = 0;
            o->motionSourceArg = (u8)o->motionGroup != 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Actor_StartMotionOnAllTracks(o, o->motions[1], FIELD(o, s16, 0x522),
                    0.0f, 0.0f);
            break;
        case 0x49:
            /* where its animation comes from: source 0, set 10 */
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
                FIELD(o, u8, CHR(0xFB8))++;
            }
        }
        break;
    }
}

/* Action 1's step 0x4A (both games' step tables): the character stands in deep water (floor kind 3, as a good guess;
   see the file's top): it blends into animation 0x1010 over 30 animation frames and keeps playing it. The other
   deep-water steps come back here. Runs every frame while the character is in the step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's steps 0x4B and 0x4C (both games' step tables), in the deep-water set: the character turns on the spot to
   the left (step 0x4B, animation 0x1013) or right (step 0x4C, animation 0x1014) at its turn speed (Char_GetTurnSpeed,
   in the game's angle units each frame; 0x10000 is a full turn). An animation change ordered from outside sends it
   back to step 0x4A. Runs every frame while the character is in one of the steps.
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

/* Action 1's steps 0x53, 0x54 and 0x55 (both games' step tables), in the deep-water set: the character holds
   animation 0x1012 (others see motion kind 0x23, not named yet) and stands still in step 0x53, turns right at its
   turn speed in step 0x54, or turns left in step 0x55. Step 0x53 does not turn at all. An animation change ordered from
   outside sends it back to step 0x4A. Runs every frame while the character is in one of the steps.
   Pieces (act[2]): 0 and 1 start the animation (unless it already plays) and run on into 2 (no break), which plays
   it.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x56 (File 1's step table D_006DED10), in the deep-water set: the character walks to its door spot
   (the spot a door or zone gives it) and plays animation 0x1016 there, then goes back to standing in the water (step
   0x4A). What the move looks like is not known yet. Walls do not stop
   it and nothing can hit it. Runs every frame while the character is in the step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x57 (File 1's step table D_006DED10), in the deep-water set: the character walks to its door spot
   the third way Char_StepToDoorSpot knows (its second input, 3; what each way does is in that function) and plays
   animation 0x1017 there, then stands on dry floor again (action 1, step 0). What the move looks like is not known
   yet. An animation change ordered from outside sends it back to step 0x4A.
   Runs every frame while the character is in the step.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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


/* Action 1's step 0x58 (File 1's step table D_006DED10), in the deep-water set: the character walks to its door spot
   and drops down into the water: it plays the drop (animation 0x1018) until it reaches the floor, then lands with a
   footstep sound, a water splash and the landing animation 0x1019, and stands in the water (step 0x4A). Before the
   drop it notes the height it falls from (Effect_RecordHeight), so the splash is sized by the fall. Runs every frame
   while the character is in the step.
   Name: worked out from what it does. The name says only "vertical"; it is listed for a rename.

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
        /* match: (kept this way to rebuild the original exactly) the height is read by name here, which builds the
           same reads as the original. Has it reached the floor? */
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

/* Action 1's step 0x59 (both games' step tables), in the deep-water set: the character stops and plays animation
   0x101A once, then goes back to standing in the water (step 0x4A). What the move looks like is not known yet.
   Nothing can hit it: the top of the step sets "never hittable" (NO_HIT_FOREVER) every frame; the sixth of a second
   (5 frames at 30 a second, 10 at 60) that piece 0 sets is overwritten the very next frame, so it changes nothing
   while the step runs. An animation change ordered from outside sends it back to step 0x4A. Runs every frame while the
   character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 3 goes to step 0x4A.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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

/* Action 1's step 0x5A (both games' step tables), in the deep-water set: the character turns round in the water: it
   plays animation 0x101B, turns half round at once, plays 0x101C, then stands in the water again (step 0x4A). Runs
   every frame while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts 0x101B; 2 plays it; 3 turns and starts 0x101C;
   4 plays it; 5 goes to step 0x4A.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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
        /* a half turn (0x8000 of the full turn 0x10000). match: (kept this way to rebuild the original exactly) it
           adds -0x8000 rather than 0x8000. */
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

/* Action 1's step 0x62 (File 1's step table D_006DED10): when a character's health condition changes (fine, caution,
   danger), it plays the animation that takes it from its old look to its new one (the table D_006E77B0, by old and new
   condition), then stands. A character that is dying (status bit 8) counts as condition 3, the dying look. When the
   table gives the plain standing animation (0x2050) it stands at once. Runs every frame while the character is in the
   step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the change animation; 2 plays it; 3 stands.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_ConditionChangeMotion(DrawObjFull *o) {
    u8 cond = o->condition;
    u16 m;

    /* dying (status bit 8): the dying look, condition 3 */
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

/* Online: tells the other players' machines that one bit of the room state changed. The room state (gRoomState) keeps
   yes-or-no marks for each room, such as which doors are locked and which switches are done; `row` is the room, `bit`
   the mark, `on` its new setting and `col` which of the room's words it is in. Runs when a door is locked or unlocked
   or a switch changes (Door_SetLockedTold, FlagWord_ClearTold, FlagWord_SetTold).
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

/* Takes a message about the game's shared state from another player's machine (online only) and applies it here. By
   the message's kind:
     0  a story flag (an event flag, such as "this door was opened") set or cleared; a set flag also records who set
        it;
     1  one bit of the room state (Net_SendFlagWord's message): a door lock or a switch; a bit set in the room's word 2
        also runs Switch_PlayByFlag here;
     2  a claim (a lock one player takes on a room-script interaction) asked for or let go. Only the machine that
        settles claims (is_session_up answers 1) answers: it gives the claim to the asker when it is free, and tells
        everyone who holds it (route_claim_slot_owner_timer_update);
     3  that answer: a refused claim loses its time; otherwise the holder is stored, and our own claim that is no
        longer the latest is let go;
     4  switch moves (RoomSwitches_BroadcastChanges's message): each switch's counter goes down;
     5  a player left: the machine that settles owners frees that player's room marks;
     6  one byte of a network record (gNetMsg; not known yet);
     7  a door locked or unlocked, with its pose (Door_SetLockedAndBindPose);
     9  an item used from afar (Item_RunRemoteOperation);
     10 three numbers of a player's tables (D_0048BE24 to D_0048BE2C; not known yet).
   Called by dispatch_received_gameplay_message, dispatch_single_gameplay_message, func_00821950 and sync_host_sub.
   Name: worked out from what it does.
   Code note: a draft. It does what the original does, but 105 of the original's 258 machine instructions differ (the
   count on the line below).

   Games: File 1 only.
   Versions: Japanese. */

/* Answers who holds claim i (a lock one player takes on a room-script interaction, gClaimHolders; not a room mark):
   0 our player holds it (online only when our claim is the latest: its request count, gClaimCounts, equals the count
   we took it at), 1 nobody holds it (its time, gClaimTimes, is 0), 2 someone else. Runs while room-script jobs wait
   for or offer a claim (InteractionJob_WaitForClaim, Job_OfferClaimedChoice, Job_OfferItem135Use,
   Job_StepRoom18VisitGate, script_op_condition_predicate_equals_one and others). Claim_WhoHolds is the same test for
   any player.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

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
