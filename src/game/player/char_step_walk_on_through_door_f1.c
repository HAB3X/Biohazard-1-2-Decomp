/* FILE 1 ONLY | game > player > char_step_walk_on_through_door_f1.c */
/* One function of File 1: Char_StepWalkOnThroughDoor. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "player_movement.h"
#include "char_action_steps.h"
#include "door_walk_on.h"
#include "char_step_walk_on_through_door_f1_decls.h"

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


/* Steps crawling under an obstacle (action 1 steps 0x43 and 0x66): shifts pos forward by walkOn, plays motion 0x2021
   while pulling the model's root and bone Z back by the remaining moveSum[2], then stands up with motion 0x2024 in
   step 0x43 or switches to step 0x74 in step 0x66 before returning to idle.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StepWalkOnThroughDoor(DrawObjFull *o) {
    f32 v[3];
    ObjModel *mdl;

    o->moveFlags |= 0x1D;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Player_SetHealthClass(o);
        o->motionKind = 7;
        o->startingMotion = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 0xF : 0x1E);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2021, 0.0f, 3.0f);
        Actor_SetTrackRestartMarks(o);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = o->walkOn;
        o->moveSum[2] = o->walkOn;
        flvecRotY(v, VER_LABEL(D_00239D30, D_002491B4) * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        ((UnalignedVec3 *)o->pos)->x += ((UnalignedVec3 *)v)->x;
        ((UnalignedVec3 *)o->pos)->y += ((UnalignedVec3 *)v)->y;
        ((UnalignedVec3 *)o->pos)->z += ((UnalignedVec3 *)v)->z;
        *(UnalignedVec3 *)o->prevPos = *(UnalignedVec3 *)o->pos;
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            switch (o->act[1]) {
            case 0x43:
                o->act[2]++;
                break;
            case 0x66:
                o->act[0] = 1;
                o->act[1] = 0x74;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_SendUpdate(o, 1);
                break;
            }
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            mdl = o->model;
            ((ModelRootOffsets *)mdl->unk828)->rootZ -= o->moveSum[2];
            ((ModelRootOffsets *)mdl->unk828)->boneZ -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            switch (o->act[1]) {
            case 0x43:
                o->act[2]++;
                break;
            case 0x66:
                o->act[0] = 1;
                o->act[1] = 0x74;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_SendUpdate(o, 1);
                break;
            }
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2024, 0.0f, 10.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = gOptions.halfRate ? 0x1E : 0x3C;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        lower_raised_weapon(o, 0x2050, 10.0f);
        break;
    }
}
