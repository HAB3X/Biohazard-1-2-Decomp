/* FILE 2 ONLY | game > player > char_step_door_align_f2.c */
/* Characters, File 2: getting exactly into place before a step that needs it.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "script.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "options.h"
#include "model.h"
#include "relation.h"
#include "char_action_steps.h"
#include "char_step_door_align_f2_decls.h"
#include "enums/condition.h"

/* A character walks to a set spot, lines itself up there, and goes on to step 0x34 of the normal action (waiting in
   a lift: Player_LiftWait).

   What the player sees: the character steps up to the lift's spot and settles onto it, facing the right way.
   When the game runs it: once a frame in steps 0x33 and 0x5D of the normal action (both use it).
   In: o, the character. standPos and standHeading are the spot. Out: nothing.

   The pieces, by the number in act[2]:
        0   note the spot; step 0x33 skips the walk
        1   start the lining-up animation (animation 0x205B for step 0x33, 0x205C for step 0x5D: two of the shared
            animations' numbers)
        2   step 0x33: ease onto the spot and heading over 20 frames of game time while the animation plays; the
            others just play the animation
        3   step 0x5D turns half round and starts animation 0x205F (the lift-waiting animation); then all go to
            action 1, step 0x34
        any other number: keep walking to the spot; then piece 1
   unk31, unkC4E and unk4E4 are working values of the character's that this step clears or keeps (not named yet).
   Name: worked out from what it does (File 1's twin is Char_StepDoorAlign).

   How the games differ: File 1's copy blends differently, has a case for step 0x64, and turns round at piece 1.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StepDoorAlignF2(DrawObjFull *o) {
    AlignFramesView *v = (AlignFramesView *)o;
    f32 n;
    s32 frames;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        switch (o->act[1]) {
        case 0x33:
            o->act[2] = 1;
            break;
        default:
            Char_StepToDoorSpot(o, 0);
        }
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x33:
            Char_StartMotion(o, 0x205B, 0.0f, VER(6.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f));
            *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
            *(s16 *)o->unkC4E = o->rot[1];
            v->alignFrames = gOptions.halfRate ? 0xA : 0x14;
            break;
        case 0x5D: /* File 2 does not turn round here and has no 0x64 */
            Char_StartMotion(o, 0x205C, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f);
            break;
        }
        break;
    case 2:
        switch (o->act[1]) {
        case 0x33:
            if (v->alignFrames != 0) {
                frames = gOptions.halfRate ? 0xA : 0x14;
                n = frames;
                v->alignFrames--;
                interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - v->alignFrames, n);
                Angle_Ease(&o->rot[1], (s16 *)o->unkC4E, &o->moveHeading, n - v->alignFrames, n);
                o->unk4E4[0] = 0;
                o->unk4E4[1] = 0;
                o->unk4E4[2] = 0;
                if (v->alignFrames == 0) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                    o->rot[1] = o->moveHeading;
                }
            }
            if (Actor_AdvanceMotionTracks(o, 1.0f)) {
                o->act[2]++; /* on to the next piece */
            }
            break;
        default:
            if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
                o->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 3:
        /* File 2 turns round only here, for 0x5D, and starts motion 0x205F. */
        switch (o->act[1]) {
        case 0x5D:
            o->rot[1] += -0x8000;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, 0x205F, 0.0f, 0.0f);
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}
