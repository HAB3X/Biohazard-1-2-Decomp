// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > step_to_door_spot.c */
/* Bringing a character to the spot in front of a door, and to the right heading, before the door's animation.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "doormot.h"
#include "thing.h"
#include "game_player_decls.h"
#include "options.h"
#include "step_to_door_spot.h"
#include "enums/condition.h"

/* How much turn the character has still to do to face moveHeading (0x10000 is a full turn; above 0 is one way, below
   0 the other). Char_StepToDoorSpot asks it to share the turn out over the frames of its walk.
   Name: worked out from what it does (the turn still left, not a turn to the left).

   Games: Both games.
   Versions: Japanese. */
static inline s16 turn_left(DrawObjFull *o) {
    return (u16)o->moveHeading - (u16)o->rot[1];
}

/* Brings a character to the spot (moveStart) and heading (moveHeading) from which it works a door, a little each call.
   Within 20 game units (or for `how` 2 and 3) it turns on the spot while it is moved over evenly (at least 6
   frames): with the walking animation (how 0), or animation 0x2021 (how 2) or 0x1011 (how 3), two turning animations
   not named yet. Further away it first starts to walk (animation 0x2001, the start of a walk), then side-steps the
   rest (animations 0x201B and 0x201C, the side-steps one way and the other, by which side the spot is on) along a
   smooth curve while it turns. `how` 1, or mark 0x80 in its status (File 2: 0x20; the same mark that stops backing
   away in push_walk_steps.c), slides there instead (Char_SlideToDoorSpot).
   Runs every frame from the door steps (Char_StepDoor, Char_StepDoorMotion and others) until it answers 1. You see the
   character step up to the door. In: o, the character; how. Out: 1 once it is there, else 0.
   Name: worked out from what it does.

   Pieces (act[2]): 0 chooses; 0xF0 the walk's start; 0xF1 the curve; 0xF2 the turn on the spot; 0xF3 there.
   Frames: 30 a second, so each frame moves the walk on twice (speed 2; speed 1 only at 60 a second).

   The `how` 1 cases inside the pieces are never reached: how 1 slides from the start.

   How the games differ: File 2 plays the side-step with a blend of -8 (-16 in danger) over its whole length, and
   works out the turn speed as if the stick were not used (mark 0x800000 of its status off); File 1 blends the side-step
   with a second animation (start_motion_with_second_motion) and keeps 12 frames of it back.

   Games: Both games.
   Versions: Japanese. */
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how) {
    Vec3 to;
    Vec3 ahead;
    f32 speed;
    f32 frames;
    f32 t;
    s16 heading;
#ifdef VERSION_F2
    s16 motion;
#else
    u16 motion;
#endif
    s8 done;
#ifdef VERSION_F2
    s32 status;
#else
    MotInfo info;
    MotRef ref;
#endif
    Vec3 way;

    speed = gOptions.halfRate ? 2.0f : 1.0f;
    o->moveFlags |= 0x4000; /* movement mark 0x4000 (what it changes is not known yet) */
    o->moveFlags &= ~2;     /* it may leave its floor */
    if (how == 1 || (o->status & VER(0x80, 0x20))) {
        return Char_SlideToDoorSpot(o);
    }
    switch (o->act[2]) {
    /* Piece 0: near (under 20 game units) or how 2, 3: turn on the spot while moving over, the turn and the move
       shared out evenly over the frames the turn takes (at least 6). Further: start walking. */
    case 0:
        ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
#ifndef VERSION_F2
        o->stickHeading = o->moveHeading;
#endif
        o->timer3 = 0;
        ahead.x = o->moveStart[0] - o->pos[0];
        ahead.z = o->moveStart[2] - o->pos[2];
        if (Math_SafeSqrt(ahead.x * ahead.x + ahead.z * ahead.z) < 20.0f || how == 2 || how == 3) {
#ifdef VERSION_F2
            status = o->status;
            o->status &= ~0x800000;
            o->easeHeading = Char_GetTurnSpeed(o); /* unk_C4E (two bytes at 0xC4E): the turn for each frame */
            o->status = status;
#else
            o->easeHeading = Char_GetTurnSpeed(o);
#endif
            o->timer3 = o->easeHeading == 0 ? 0.0f : flAbs(turn_left(o) / o->easeHeading);
            if (((s16)(o->moveHeading - o->rot[1]) < 0 ? -1 : 1) == -1) {
                switch (how) {
                case 0:
#ifndef VERSION_F2
                case 1:
#endif
                    Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
                    break;
                case 2:
                    Char_StartMotion(o, 0x2021, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1011, 0.0f, 20.0f);
                    break;
                }
                o->easeHeading = -o->easeHeading;
            } else {
                switch (how) {
                case 0:
#ifndef VERSION_F2
                case 1:
#endif
                    Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
                    break;
                case 2:
                    Char_StartMotion(o, 0x2021, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1011, 0.0f, 20.0f);
                    break;
                }
            }
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
            ((Vec3 *)o->moveSum)->x = o->moveStart[0] - o->pos[0];
            ((Vec3 *)o->moveSum)->y = o->moveStart[1] - o->pos[1];
            ((Vec3 *)o->moveSum)->z = o->moveStart[2] - o->pos[2];
            if (o->timer3 < 7) {
                o->easeHeading = o->easeHeading * ((1.0f + o->timer3) / 6.0f);
                o->timer3 = 6;
                ((Vec3 *)o->moveSum)->x /= o->timer3;
                ((Vec3 *)o->moveSum)->y /= o->timer3;
                ((Vec3 *)o->moveSum)->z /= o->timer3;
            } else {
                ((Vec3 *)o->moveSum)->x /= o->timer3;
                ((Vec3 *)o->moveSum)->y /= o->timer3;
                ((Vec3 *)o->moveSum)->z /= o->timer3;
            }
            o->act[2] = 0xF2;
        } else {
            o->act[2] = 0xF0;
            Char_StartMotion(o, 0x2001, 0.0f, -20.0f);
        }
        break;
    /* Piece 0xF0: the walk's start plays until its mark 0x10 is gone; then the side-step toward the spot, and the turn
       per frame over its length. */
    case 0xF0:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->motionTracks[0].event & 0x10) {
            break;
        }
        o->act[2]++; /* on to the next piece */
        ahead.x = Angle_Sin16(o->moveHeading);
        ahead.z = Angle_Cos16(o->moveHeading);
        ahead.y = 0.0f;
        to.x = o->moveStart[0] - o->pos[0];
        to.y = o->moveStart[1] - o->pos[1];
        to.z = o->moveStart[2] - o->pos[2];
        /* Flat: the height left out. match: (kept this way to rebuild the original exactly) this and the [2] below are
           written as list places, so the game keeps the three numbers in memory as the original does. */
        ((f32 *)&to)[1] = 0.0f;
        flvecNormalize(&to.x);
        heading = flConvertRtoS(flArcTan2(to.x, ((f32 *)&to)[2]));
        t = flAbs(flvecInnerProduct(&to.x, &ahead.x));
        motion = (s16)(o->moveHeading - heading) > 0 ? 0x201B : 0x201C;
#ifdef VERSION_F2
        Char_StartMotion(o, motion, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f);
        o->timer3 = (8.0f + o->motionTracks[0].endFrame) / speed;
#else
        start_motion_with_second_motion(o, motion, motion, t);
        switch (how) {
        case 0:
            break;
        case 1:
            ref = *Char_GetMotionRef(o, (u16)D_006E78F0[o->doorAction].motion);
            Char_UnpackMotionRef(o, &info, &ref);
            Player_StartOwnMotion(o, info.frame1, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
            o->motionTracks2[1].endFrame = 0.0f;
            break;
        }
        o->timer3 = (o->motionTracks[0].endFrame - 12.0f) / speed;
#endif
        o->easeHeading = turn_left(o) / o->timer3;
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        break;
    /* Piece 0xF1: turn a little and move along a smooth curve (one that starts and ends going the given ways, a kind
       called a Hermite curve) from where it started to the spot; when the animation ends, it is there. */
    case 0xF1:
        if (o->timer3 != 0) {
            o->timer3--;
            o->rot[1] += o->easeHeading;
            way.x = o->moveStart[0] - ((Vec3 *)o->moveSum)->x;
            way.y = o->moveStart[1] - ((Vec3 *)o->moveSum)->y;
            way.z = o->moveStart[2] - ((Vec3 *)o->moveSum)->z;
            frames = VER(o->motionTracks[0].endFrame - 12.0f, o->motionTracks[0].endFrame) / speed;
            t = plFCVFcurveInterpolateHermite((frames - o->timer3) / frames, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            t *= flvecCalcLength(&way.x);
            flvecNormalize(&way.x);
            way.x *= t;
            way.y *= t;
            way.z *= t;
            o->pos[0] = ((Vec3 *)o->moveSum)->x + way.x;
            o->pos[1] = ((Vec3 *)o->moveSum)->y + way.y;
            o->pos[2] = ((Vec3 *)o->moveSum)->z + way.z;
        }
#ifdef VERSION_F2
        done = Actor_AdvanceMotionTracks(o, 1.0f);
#else
        switch (how) {
        case 0:
            done = advance_four_tracks_then_blend(o, o->motionSpeed, o->motionTracks[0].weight);
            break;
        case 1:
            Actor_RunMotionEvents(o, o->motionSpeed);
            Actor_AdvanceTrackAndEvaluate(o, 0, o->motionSpeed, 1);
            done = Actor_AdvanceTrackAndEvaluate(o, 0, o->motionSpeed, 0);
            Actor_BlendTracks(o, 0, o->motionTracks[0].weight, 1.0f - o->motionTracks[0].weight);
            advance_track_and_extract_motion(o, 1, o->motionSpeed);
            break;
        }
#endif
        if (done > 0) {
            o->act[2] = 0xF3;
        }
        ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
        break;
    /* Piece 0xF2: turn and move by the even shares until the frames run out; then it is there. */
    case 0xF2:
        if (o->timer3-- != 0) {
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
            o->rot[1] += o->easeHeading;
            o->pos[0] += ((Vec3 *)o->moveSum)->x;
            o->pos[1] += ((Vec3 *)o->moveSum)->y;
            o->pos[2] += ((Vec3 *)o->moveSum)->z;
            break;
        }
        /* fall through */
    /* Piece 0xF3: put it exactly on the spot and heading. */
    case 0xF3:
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        return 1;
    }
    return 0;
}
