/* BOTH GAMES | game > enemies > giant bee > turn_surface.c */
/* The giant bee (enemy type 6): its step for moving onto another surface (action 1, step 7).

   Games: Both games.
   Versions: Japanese. */

#include "giant_bee.h"

/* Action 1, step 7: the bee moves onto another surface round a corner, or between the floor, a wall and the ceiling. It
   plays a corner motion (9, or 0xA for an outside corner) that carries it round; on the first and last frame its
   animation does not move it. Then it goes back to the step it was in (kept in act[3]) at that step's piece 1, with the
   motion it had (savedMotion), lined up with the new surface, and tells the other players' machines.
   When the game runs it: every frame of the step; you see it crawl round the corner. In: t, the bee. Out: nothing.
   Pieces (the first piece is set by whoever starts the step, start_surface_turn):
     0 a corner on the same kind of surface (motion 9), then 4;  1 an outside corner (motion 0xA), then 4;
     2 from the floor onto a wall or back (motion 9), then 5;    3 from a wall onto the ceiling or back (motion 9), then
       6.
     Pieces 4, 5 and 6 wait for the motion's end; 5 and 6 also change where it holds on (posture).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_ChangeSurfaceStep(Thing *t) {
    BeeTail *bee = (BeeTail *)t;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantBee_PlayMotion(t, 9, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantBee_PlayMotion(t, 0xA, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantBee_PlayMotion(t, 9, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        GiantBee_PlayMotion(t, 9, 0.0f);
        break;
    case 4:
        /* Same kind of surface: back to its old step and motion. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, bee->savedMotion, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Quat_AlignToAxis(bee->alignQuat, &bee->refVec.x, (s8)t->posture);
            t->tellOthers = 7; /* online: send where it is, what it does and the surface it holds */
        }
        break;
    case 5:
        /* Floor and wall swap: back to its old step and motion. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            GiantBee_PlayMotion(t, bee->savedMotion, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Quat_AlignToAxis(bee->alignQuat, &bee->refVec.x, (s8)t->posture);
            t->tellOthers = 7; /* online: send where it is, what it does and the surface it holds */
        }
        break;
    case 6:
        /* Wall and ceiling swap: back to its old step and motion. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            GiantBee_PlayMotion(t, bee->savedMotion, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Quat_AlignToAxis(bee->alignQuat, &bee->refVec.x, (s8)t->posture);
            t->tellOthers = 7; /* online: send where it is, what it does and the surface it holds */
        }
        break;
    }
    /* Every frame: its drawing matrix's place (the last column of the grid) follows its position. */
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

