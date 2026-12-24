/* FILE 1 ONLY | game > enemies > zombie > zombie_choose_door_step_f1.c */
/* Action 7 (door): tests the zone 70 units ahead of it and picks its next step from the door request found there (or
   from the door's state when none is), then moves five units a frame toward the stored point. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "zombie_choose_door_step_f1_decls.h"


/* Action 7 (door): tests the zone 70 units ahead of it and picks its next step from the door request found there
   (or from the door's state when none is), then moves five units a frame toward the stored point.
   File 1 only. */
void Zombie_ChooseDoorStep(Thing *t) {
    DoorStepView *v = (DoorStepView *)t;
    Vec3 pt;
    Vec3 rot;
    f32 dx;
    f32 dz;
    s16 yaw;
    s32 status;

    t->skipRootMotion = 1;
    t->moveFlags = 4;
    pt.x = 0.0f;
    pt.y = 0.0f;
    pt.z = 70.0f;
    Actor_RotateVector(t, &pt.x, &rot.x);
    pt.x = t->pos[0] + rot.x;
    pt.y = t->pos[1] + rot.y;
    pt.z = t->pos[2] + rot.z;
    v->active = 0;
    v->kind = 0;
    Zone_Trigger(50.0f, &pt.x, (DrawObjFull *)t, 4);
    if (v->active != 0) {
        switch (v->kind) {
        case 0:
            Enemy_EnterAction(t, 7, 3);
            return;
        case 7:
            t->act[2] = 3;
            t->unkD7A = 1;
            t->timer1 = 0x78 / gFrameStep;
            t->noHitTimer = 0xFF;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            Switch_SetUpFromZone((s32)t, v->door);
            break;
        case 0x1A:
        case 0x29:
            switch (Switch_GetStatus(v->door)) {
            case 1:
            case 6:
                t->act[2] = 3;
                t->unkD7A = 1;
                t->timer1 = 0x78 / gFrameStep;
                t->noHitTimer = 0xFF;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                Switch_SetUpFromZone((s32)t, v->door);
                break;
            case 5:
                t->act[2] = 4;
                Zombie_SetMotionBlend(t, 0, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                break;
            case 4:
                t->act[2] = 5;
                t->unkD7A = 1;
                t->timer1 = 0x1E;
                t->noHitTimer = 0xFF;
                Actor_StartDoorModelProgram(t, v->arg);
                Zombie_SetMotionBlend(t, 0, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                break;
            default:
                t->act[2] = 6;
                Zombie_SetMotionBlend(t, 0x57, 0);
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 6;
            Zombie_SetMotionBlend(t, 0x57, 0);
            break;
        }
    } else {
        status = Switch_GetStatus(v->door);
        if (status == 1 || status == 6) {
            t->act[2] = 3;
            t->unkD7A = 1;
            t->timer1 = 0x78 / gFrameStep;
            t->noHitTimer = 0xFF;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            Switch_SetUpFromZone((s32)t, v->door);
        }
    }
    dx = v->goal[0] - t->pos[0];
    dz = v->goal[2] - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 5.0f)) {
        yaw = Geom_HeadingTo(t->pos, v->goal);
        t->pos[0] = t->pos[0] + 5.0f * Angle_Sin16(yaw);
        t->pos[2] = t->pos[2] + 5.0f * Angle_Cos16(yaw);
    }
}
