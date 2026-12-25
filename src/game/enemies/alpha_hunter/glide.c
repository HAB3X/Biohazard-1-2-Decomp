/* BOTH GAMES | game > enemies > alpha hunter > glide.c */
/* Gliding an Alpha Hunter, in online play, to the place and heading another player's machine sent for it, over 20
   frames.

   When the game runs it: every frame the hunter is in action 1, step 11. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "alpha_hunter.h"
#include "alpha_hunter_actions.h"

#ifdef VERSION_F2
#define HUNTER_SWITCH_MOTION AlphaHunter_ChangeMotionF2
#else
#define HUNTER_SWITCH_MOTION AlphaHunter_ChangeMotion
#endif

/* Action 1, step 11 (online play): the hunter glides to the place and heading another player's machine sent for it,
   so the player sees it walk (motion 1) or run (motion 3) there smoothly instead of jumping. The message gives the
   distance and the turn to cover, and the step splits them into 20 even shares, one a frame (two thirds of a second).
   On the last frame it is put exactly at the sent place and heading and goes back to the action, step, piece and
   timers it was in before. While it glides, walls do not stop it and nothing can hit it (its move switches 5, here
   called moveKind), and its animation does not move it (skipRootMotion, here called gliding).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_GlideToSentPose(GlideActor *a) {
    a->moveKind = 5;
    a->gliding = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->steps = 20;
        a->stepPos[0] /= a->steps;
        a->stepPos[1] /= a->steps;
        a->stepPos[2] /= a->steps;
        a->stepYaw /= a->steps;
        if (a->useRun != 0) {
            HUNTER_SWITCH_MOTION((Thing *)a, 3);
            Actor_SetTrackRestartMarks((DrawObjFull *)a); /* mark every animation layer to start over */
        } else {
            HUNTER_SWITCH_MOTION((Thing *)a, 1);
            Actor_SetTrackRestartMarks((DrawObjFull *)a); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->stepPos, a->pos);
        a->rot[1] += a->stepYaw;
        if (--a->steps <= 0) {
            *(Vec3 *)a->pos = a->savedPos;
            a->rot[1] = a->savedYaw;
            a->act[0] = a->savedAct[0];
            a->act[1] = a->savedAct[1];
            a->act[2] = a->savedAct[2];
            a->act[3] = a->savedAct[3];
            a->waitA = a->savedWaitA;
            a->waitB = a->savedWaitB;
        }
        break;
    }
}
