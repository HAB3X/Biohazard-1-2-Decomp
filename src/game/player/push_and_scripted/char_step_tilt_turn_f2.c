/* FILE 2 ONLY | game > player > push and scripted > char_step_tilt_turn_f2.c */
/* Characters, File 2: a three-part move in which the character goes down flat, turns half round, and gets up again.

   Games: File 2 only.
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
#include "char_step_tilt_turn_f2_decls.h"

/* A character goes down flat, turns half round, and gets up.

   What the player sees: the character drops to lie flat (its body tilting to the floor), comes round facing the other
   way, and stands up again.
   When the game runs it: once a frame while the character is in this step (File 2's step table in
   game_ptr_tables_f2.c).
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
        5, 6  play it; then stand
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
           Npc_MayInteractWith). No "break" at its end: piece 1 follows at once. */
        o->motionKind = 0x41;
        o->unkD10[0] = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
                if (!(o->unk1E4 < v->motionLength / 2.0f)) {
            o->unk31[1] = 0xFF; /* from half way: its no-hit timer at "never runs out" (NO_HIT_FOREVER) */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        o->rot[1] += -0x8000;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)D_0071E078);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->unk31[1] = 0xFF; /* nothing can hit it (its no-hit timer at NO_HIT_FOREVER) */
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->unk31[1] = 0xFF; /* nothing can hit it */
        break;
    case 0xFF:
        o->act[2] = 5;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* Only the character played on this machine blends into the getting-up animation (over 10 frames). */
        Char_StartMotionRef(o, 0.0f, o->kind == gGamePlayerNo[0] ? 10.0f : 0.0f, (MotRef *)D_0071E080);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->unk31[1] = gOptions.halfRate ? 0xF : 0x1E; /* safe from hits for half a second more */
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
