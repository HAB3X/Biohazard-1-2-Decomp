/* FILE 2 ONLY | game > player > push and scripted > char_step_tilt_turn_f2.c */
/* Characters, File 2: a three-part move in which the character goes down flat, turns half round, and gets up again. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "thing.h"
#include "char_step_tilt_turn_f2_decls.h"

/* A character goes down flat, turns half round, and gets up.

   What the player sees: the character drops to lie flat (its body tilting to the floor), comes round facing the other
   way, and stands up again. When the game runs it: once a frame while the character is in this step (File 2's step
   table, whose rows from 0x720000 on are f2_D_00720000 in game_ptr_tables_f2.c).
   In: o, the character. act[3] not 0 starts the first animation at frame 12. Out: nothing; at the end it stands in the
   normal action. A change of animation ordered from outside ends the step at once, standing.
   How it differs from Char_StepTilt: the half turn in the middle, and the tilt toward flat is spread over the whole
   going-down animation (its length in animation frames, halved at 30 frames a second because the animation then moves
   on two of its frames each game frame).

   The pieces, by the number in act[2]:
                0, 1  start the going-down animation (kept in D_0071E070) and the tilt toward flat
        2     play it; from half way nothing can hit the character
        3, 4  turn half round and play the middle animation (kept in D_0071E078)
        0xFF  start the getting-up animation (kept in D_0071E080) and the tilt back to upright
        5, 6  play it; then stand */
void Char_StepTiltTurnF2(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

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
        /* Piece 0: others see motion kind 0x41 (not named yet; monsters do not notice a character in it,
           Enemy_NoticesCharacter). No "break" at its end: piece 1 follows at once. */
        o->motionKind = 0x41;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* two marks on the main animation: 2, its move is not blended in; 0x80, not known yet */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, o->act[3] ? 12.0f : 0.0f, 10.0f, (MotRef *)D_0071E070); /* File 2 can start later in */
        Actor_SetTrackRestartMarks(o);
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        if (!(o->motionTracks[0].frame < v->motionLength / 2.0f)) {
            o->noHitTimer = NO_HIT_FOREVER; /* from half way: nothing can hit it */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        o->rot[1] += -0x8000;
        /* two marks on the main animation: 2, its move is not blended in; 0x80, not known yet */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)D_0071E078);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 0xFF:
        o->act[2] = 5;
        /* two marks on the main animation: 2, its move is not blended in; 0x80, not known yet */
        or_primary_motion_track_flags_82(o);
        /* Only the character played on this machine blends into the getting-up animation (over 10 frames). */
        Char_StartMotionRef(o, 0.0f, o->kind == gGamePlayerNo[0] ? 10.0f : 0.0f, (MotRef *)D_0071E080);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->noHitTimer = gOptions.halfRate ? 0xF : 0x1E; /* safe from hits for half a second more */
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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
