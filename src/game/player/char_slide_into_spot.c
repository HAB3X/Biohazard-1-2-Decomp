/* BOTH GAMES | game > player > char_slide_into_spot.c */
/* Characters: walking to a spot, settling onto it with one long animation, and going on to a following step.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "game.h"
#include "zonerec.h"
#include "relation.h"
#include "uiscreen.h"
#include "model.h"
#include "char_slide_into_spot_decls.h"
#include "enums/condition.h"


/* A character walks to a spot, settles onto it while one animation plays, and at frame 130 of that animation goes on to
   another step.

   What the player sees: the character steps into place and carries out one long move there (the animation the
   motion reference D_006D5950 names; which move it shows is not named yet).
   When the game runs it: once a frame while the character is in step 0xBE of the normal action (action 1).
   In: o, the character. standPos and standHeading give the spot (the character goes 10 units to one side of it).
   Out: nothing. A change of animation ordered from outside ends the step at once, standing.

   The pieces, by the number in act[2]:
        0         note the spot; within 40 units of it, skip the walk
        (others)  walk to the spot
        1         start the animation and work out where it will carry the character
        2, 3, 4   ease onto that place and heading over 20 frames of game time. At frame 130: piece 2 goes to
                  action 1, step 0xC1; piece 3 to step 0xBF; piece 4 to step 0xC0 (3 and 4 tell the other players).
                  Steps 0xBF and 0xC1 play one of two follow-on moves of the same set and stand; 0xC0 plays a move
                  with no shadow and goes on to step 0xC8. Piece 1 always goes on to piece 2: pieces 3 and 4 run
                  only when other code puts the character there (none of our C does).

   The motion kind it shows others is 0x30 (a special move, not named yet). Every frame it also sets unk31[1] to
   0xFF and keeps unk4E4 at 0 (two of the character's working values, not named yet); unkD10[0] is set to 1 as the
   step starts. On arrival at the spot, timer0 is set to 300 frames (10 seconds), which this step does not read.
   Name: worked out from what it does.

   How the games differ: File 2 blends into the animation by the character's condition, and reads its own copy of
   the number two pi (used to turn a heading into an angle).

   Games: Both games.
   Versions: Japanese. */
void Char_SlideIntoSpotThenEndAction(DrawObjFull *o) {
    f32 w[3];
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0x1F; /* for this frame: nothing stops, moves or hits it */
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        w[0] = 10.0f;
        w[2] = 0.0f;
        w[1] = 0.0f;
        flvecRotY(w, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)w)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)w)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)w)->z;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
            o->timer0 = 300;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(10.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f),
                            (MotRef *)D_006D5950);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptionsHalfRate[0] ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xC1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 3:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xBF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            break;
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 4:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xC0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            break;
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
