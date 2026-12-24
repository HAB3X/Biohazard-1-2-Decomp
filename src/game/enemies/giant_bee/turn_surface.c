/* BOTH GAMES | game > enemies > giant bee > turn_surface.c */
/* Giant bee (type 6): surface transition step (action 1, step 7). */

#include "giant_bee.h"

/* Action 1, step 7. Changes to another surface and restores the saved step and motion.
   Both games. */
void GiantBee_ChangeSurfaceStep(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;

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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, bee->oldMotion, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Quat_AlignToAxis(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 5:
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
            GiantBee_PlayMotion(t, bee->oldMotion, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Quat_AlignToAxis(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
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
            GiantBee_PlayMotion(t, bee->oldMotion, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Quat_AlignToAxis(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

