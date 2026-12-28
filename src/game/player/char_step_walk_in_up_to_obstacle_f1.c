/* FILE 1 ONLY | game > player > char_step_walk_in_up_to_obstacle_f1.c */
/* One function of File 1: Char_StepWalkInUpToObstacle. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "player_movement.h"
#include "char_action_steps.h"
#include "door_walk_on.h"
#include "char_step_walk_in_up_to_obstacle_f1_decls.h"

/* Lowers the weapon back to action 1 idle motion over blend frames.
   Games: File 1 only.
   Versions: Japanese. */
static inline void lower_raised_weapon(DrawObjFull *o, s16 idle, f32 blend) {
    o->motionKind = 0;
    o->actionFlags &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, idle, 0.0f, blend);
    Actor_SetTrackRestartMarks(o);
}


/* Steps a contact-bounded approach walk (action 1 step 0x3A, File 2 0x3B): probes ahead up to walkOn and caps the
   travel 55 units short of a hit, steps Char_StepWalk while refreshing floor height at the model root, and compensates
   the model root and bone Z until moveSum[2] reaches 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StepWalkInUpToObstacle(DrawObjFull *o) {
    f32 v[3];
    UnalignedVec3 saved;
    UnalignedVec3 saved1;
    ObjModel *mdl;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        Player_SetHealthClass(o);
        o->motionKind = 0x44;
        o->act[2] = 0;
        o->startingMotion = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 0xF : 0x1E);
        o->motionSpeed = 1.0f;
        o->motion = 0;
        o->rot[1] = o->standHeading;
        if (Char_ProbeAhead(o, -1, 0, o->walkOn)) {
            *(UnalignedVec3 *)v = *(UnalignedVec3 *)o->probeHit;
            v[1] = o->pos[1];
            o->moveSum[2] = flvecCalcDistance(o->pos, v) - 55.0f;
        } else {
            o->moveSum[2] = o->walkOn;
        }
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = o->moveSum[2];
        flvecRotY(v, VER_LABEL(D_00239D30, D_002491B4) * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        ((UnalignedVec3 *)o->pos)->x += ((UnalignedVec3 *)v)->x;
        ((UnalignedVec3 *)o->pos)->y += ((UnalignedVec3 *)v)->y;
        ((UnalignedVec3 *)o->pos)->z += ((UnalignedVec3 *)v)->z;
        *(UnalignedVec3 *)o->prevPos = *(UnalignedVec3 *)o->pos;
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        saved = *(UnalignedVec3 *)o->pos;
        *(UnalignedVec3 *)o->pos = ((ModelRootOffsets *)o->model->unk828)->pos;
        o->pos[1] = saved.y;
        Char_UpdateFloor(o);
        *(UnalignedVec3 *)o->pos = saved;
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            o->act[3] = 2;
            break;
        }
        o->act[3] = 1;
        break;
    case 1:
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        saved1 = *(UnalignedVec3 *)o->pos;
        *(UnalignedVec3 *)o->pos = ((ModelRootOffsets *)o->model->unk828)->pos;
        o->pos[1] = saved1.y;
        Char_UpdateFloor(o);
        *(UnalignedVec3 *)o->pos = saved1;
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            o->act[3]++;
        }
        break;
    case 2:
        o->unk31[1] = gOptions.halfRate ? 0x1E : 0x3C;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        lower_raised_weapon(o, 0x2050, 10.0f);
        break;
    }
}
