/* BOTH GAMES | game > player > push and scripted > push_and_scripted_tilt_and_turn.c */
/* Two of the characters' own special actions (Jim's lie-down and Yoko's turn-and-tilt), a turn on the spot, and a walk
   to a door spot that plays a set animation.

   Special actions are steps of action 2 (using an item; act[1] is the step): File 1's table D_006DF100
   (game_ptr_tables_f1.c) has one per character at steps 0x14 to 0x1B, Kevin to Cindy. File 2's table f2_D_00720000
   (game_ptr_tables_f2.c) lists them twice, at rows 0x0A to 0x11 and 0x14 to 0x1B. "Tilt" is the body's lean towards
   the ground: tilt runs from 0 (upright) to 1 (flat), moved each frame by tiltStep while action flag 1 is on.

   Frames: 60 a second; with gOptions.halfRate the game runs at 30 and halves its frame counts. Angles: 0x10000 is a
   full turn.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "thing.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_movement.h"
#include "game_player_push_and_scripted_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "and_scripted_tilt_and_turn_decls.h"
#include "enums/condition.h"
#include "game_player_push_and_scripted_types.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Jim's own special action: he lies down flat, stays down while the player holds the run control, then gets up. Nothing
   can hit him while he goes down and lies there.

   When the game runs it: once a frame in action 2, step 0x16 (File 1's D_006DF100; rows 0xC and 0x16 of File 2's
   f2_D_00720000). Jim's control check (Jim_CheckSpecialAction) sends it to piece 0xFF when the player lets go
   or his virus gauge reaches its limit.
   In: o, the character. Out: nothing; at the end he stands in the normal action.
   What the player sees: the lie-down animation (D_006DC480, its list; the body tilts flat over about half a second:
   32 frames at 60 a second, 16 at 30), an effect as he lands at frame 32 of it (Effect_Spawn41AtActor: effect 0x41,
   the one the fall and knock-down steps also start), the lying pose (D_006DC488), then the get-up (D_006DC490,
   tilting back over two thirds of a second: 40 frames at 60 a second, 20 at 30).
   Name: worked out from what it does (first given by a fan's label list).

   Pieces (act[2]):
     0     start (runs on into 1)
     1     start lying down
     2     play it to the end; the effect at frame 32
     3, 4  lie there
     0xFF  (entered from the control check) start getting up
     5     play the get-up to its end
     6     stand

   How the games differ: File 1 keeps him unhittable in every piece until the get-up (noHitTimer 0xFF); File 2 makes
   him unhittable only in pieces 0 and 1 and the first 30 frames of piece 2. From piece 3 on he keeps a mark set in his
   status: 0x20000000 in File 1, 0x800 in File 2 (in File 2 that mark is "cannot be hurt"; what File 1's mark changes
   is not known yet).

   Games: Both games.
   Versions: Japanese. */
void Char_StepTilt(DrawObjFull *o) {
    o->flags &= ~0x100; /* flag 0x100 off (what it does is not known yet) */
#ifndef VERSION_F2
    o->noHitTimer = 0xFF;   /* File 2 sets it in steps 0 to 2 instead */
#endif
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
#endif
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0; /* aim level */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
#endif
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC480); /* lying down, blended in over 10 frames */
        /* tilt from upright to flat over 32 frames (16 at 30 frames a second) */
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        break;
    case 2:
#ifdef VERSION_F2
        if (o->motionTracks[0].frame < 30.0f) {
            o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        }
#endif
        if (Motion_PassesFrame(o, 0, 32.0f, 1.0f)) { /* at frame 32 of the animation, an effect at him */
            Effect_Spawn41AtActor(o);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* the animation has ended */
            o->act[2]++; /* on to the next piece */
        }
        /* something turned the tilt off: start it again */
        if (!(o->actionFlags & 1)) {
            o->actionFlags |= 1;
            o->tilt = 0.0f;
            o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        o->status |= VER(0x20000000, 0x800); /* his status mark (see the opening), set every frame from here on */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC488); /* the lying pose */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 4:
        /* lie there until the control check sends it to 0xFF */
        o->status |= VER(0x20000000, 0x800);
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 0xFF:
        /* get up: start the get-up animation and tilt back to upright over 40 frames (20 at 30 a second) */
        o->act[2] = 5;
        o->status |= VER(0x20000000, 0x800);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC490); /* start the animation D_006DC490, blended in over 10 frames */
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? 20.0f : 40.0f));
        break;
    case 5:
        o->status |= VER(0x20000000, 0x800);
        o->noHitTimer = 0; /* he can be hit again */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* the get-up has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
        o->status |= VER(0x20000000, 0x800);
        o->noHitTimer = 0;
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
        break;
    }
}


/* Yoko's own special action in File 1: she tilts to the ground, turns half round (0x8000) and plays a second
   animation, then gets up. Nothing can hit her from half way through the first animation until 30 frames after she
   starts getting up.

   When the game runs it: once a frame in action 2, step 0x1A (File 1's D_006DF100). An outside change of animation
   ends it at once: she stands. File 2's copy is Char_StepTiltTurnF2.
   In: o, the character. Out: nothing. The tilt takes the length of the animation (motionLength, the animation's
   length in frames at 60 a second; half as many frames at 30 a second).
   What the player sees: Yoko leans to the ground, turns round, holds a second pose, then gets up.
   Name: worked out from what it does (first given by a fan's label list).

   Pieces (act[2]):
     0     start (runs on into 1)
     1     start the lean (D_006DC4E0, its animation list) and tilt down
     2     play it to the end; unhittable from half way
     3     turn half round; start the second pose (D_006DC4E8)
     4     play it to the end
     0xFF  start getting up (D_006DC4F0), tilting back
     5     play the get-up to its end
     6     stand

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepTiltTurn(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

    /* told to change its animation from outside: stand at once */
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
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0; /* aim level */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4E0); /* the first animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* tilt down over the animation's length */
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        if (!(o->motionTracks[0].frame < v->motionLength / 2.0f)) { /* half way through: nothing can hit her */
            o->noHitTimer = NO_HIT_FOREVER;
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        o->rot[1] += -0x8000; /* turn half round */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC4E8); /* the second animation, at once */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* it has ended: get up */
            o->act[2] = 0xFF;
        }
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 0xFF:
        o->act[2] = 5;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4F0); /* getting up */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->noHitTimer = gOptions.halfRate ? 0xF : 0x1E; /* safe for 30 more frames (15 at 30 a second) */
        /* tilt back to upright over the animation's length */
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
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
        break;
    }
}
#ifndef VERSION_F2   /* File 2's copy is in push_and_scripted_f2.c */
/* Steps 117 and 118 (0x75, 0x76) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E (the one
   step 0x63 leads into after a climb; what it looks like is not worked out yet), the character turns on the spot at
   its turn speed, one way in step 0x75 and the other in 0x76, holding that move's animation (D_006DC188, its list:
   animation 0x2DE). File 2's copy has the same name (push_and_scripted_f2.c).
   What the player sees: the character turns on the spot while keeping that pose.

   When the game runs it: once a frame in one of these steps. An outside change of animation sends it back to step
   0x74.
   In: o, the character. Out: nothing. Others see motion kind 0x2D.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_SteerWhileTurningInPlace(DrawObjFull *o) {
    o->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* told to change its animation: back to step 0x74 */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    /* turn by its turn speed: step 0x75 one way, 0x76 the other */
    switch (o->act[1]) {
    case 0x75:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x76:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o); /* forget the place it started from: this move travels */
        o->act[2]++; /* on to the next piece */
        /* the animation does not move it this frame (rootMove: its own move, x, y and z) */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        /* match: (kept this way to rebuild the original exactly) the third zero is written as a decimal number, so the
           game keeps one zero for it and for the animation calls below. */
        *(f32 *)&o->rootMove[2] = 0.0f;
        /* start the turning animation unless animation 0x2DE already plays (both steps use the same one) */
        if (o->motion != 0x2DE) {
            switch (o->act[1]) {
            case 0x75:
                /* start the animation D_006DC188, blended in over 20 frames */
                Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
                break;
            case 0x76:
                /* start the animation D_006DC188, blended in over 20 frames */
                Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
                break;
            }
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif
#ifdef NON_MATCHING   /* 7 words: the order of the motion call's argument loads */
/* Steps 0x8E and 0x8F of action 1 (File 1): the character walks to a door's spot, plays an animation there, then goes
   on to step 0x90 (from 0x8E) or 0x91 (from 0x8F), where it finishes its work at the door.

   When the game runs it: once a frame in one of these steps. An outside change of animation ends it: it stands.
   What the player sees: the character steps up to the door and starts its work there.
   In: o, the character (standPos and standHeading are the spot). Out: nothing. The animation is row 0 of D_006DC270
   (the door-hold and leaving animations) for step 0x8E, row 5 for 0x8F, three rows on when the character is in
   Danger (CONDITION_DANGER).
   Name: worked out from what it does (first given by a fan's label list; the numbers are its two steps).

   Pieces (act[2]):
     0  start; walk to the spot (runs on into the walk)
     any other number: walk to the spot, then piece 1
     1  start the animation
     2  play it to the end
     3  go on to step 0x90 or 0x91

   Code note: not yet rebuilt exactly (NON_MATCHING): 7 of the compiled instructions differ, in the order the game
   gathers what it hands to the animation call.

   Games: File 1 only.
   Versions: Japanese. */
void align_states8e_8f(DrawObjFull *o) {
    u16 base;
    u16 extra;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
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
        o->motionKind = 0x33; /* what others see it doing: number 0x33, at a door (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* no movement from the animation; the door's spot, at the character's own height */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1); /* the first step towards the spot */
        /* runs on into the walk */
    default:
        if (Char_StepToDoorSpot(o, 1)) { /* at the spot */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* the animation's row: 0 for step 0x8E, 5 for 0x8F, three rows on in danger */
        base = o->act[1] == 0x8E ? 0 : 5;
        extra = o->condition == CONDITION_DANGER ? 3 : 0;
        base += extra;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + base * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        /* on to finishing the work at the door: step 0x90 from 0x8E, 0x91 from 0x8F */
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0x8E ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}
#endif
