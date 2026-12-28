/* FILE 2 ONLY | game > enemies > licker > licker_change_surface_f2.c */
/* How File 2's licker changes from one surface to another. */

#include "common.h"
#include "licker_change_surface_f2.h"

/* Goes over to another surface: the motion by the one it had, and then the step it was told, on the new surface.
   Runs as entry 12 of the table that Licker_RunMovingAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_ChangeSurfaceStep(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 5;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->skipRootMotion = 1;
        if (t->motion == 10) {
            Licker_SetMotionF2(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotionF2(t, 0xF, 0.0f);
        } else {
            Licker_SetMotionF2(t, 8, 0.0f);
        }
        break;
    case 1:
        t->act[2] = 4;
        t->skipRootMotion = 1;
        if (t->motion == 10) {
            Licker_SetMotionF2(t, 0x10, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotionF2(t, 0x11, 0.0f);
        } else {
            Licker_SetMotionF2(t, 9, 0.0f);
        }
        break;
    case 2:
        t->act[2] = 5;
        t->skipRootMotion = 1;
        ((LickerSurface *)t)->unkD30 = t->motion;
        if (t->motion == 10) {
            Licker_SetMotionF2(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotionF2(t, 0xF, 0.0f);
        } else {
            Licker_SetMotionF2(t, 8, 0.0f);
        }
        break;
    case 3:
        t->act[2] = 6;
        t->skipRootMotion = 1;
        if (t->motion == 10) {
            Licker_SetMotionF2(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotionF2(t, 0xF, 0.0f);
        } else {
            Licker_SetMotionF2(t, 8, 0.0f);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((LickerSurface *)t)->tilt, ((LickerSurface *)t)->normal, (s8)t->posture);
            Licker_SnapToSurface(t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1;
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
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((LickerSurface *)t)->tilt, ((LickerSurface *)t)->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1;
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
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((LickerSurface *)t)->tilt, ((LickerSurface *)t)->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}
