/* BOTH GAMES | game > enemies > scissortail > scissortail_update.c */
/* The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the
   function of its current action, moves it and keeps it above the floor. */

#include "scissortail_update_decls.h"

/* The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves it and keeps it above the floor. Outside scenario 6 a live one of variant 0 also has bones
   41 and 42 scaled.
   Both games. */
void Scissortail_Update(Thing *t) {
    DrawObjFull *target;
    s32 r;
    s32 step;
    f32 lowest;

    *(f32 *)&t->unkD1C[0xC] = t->floorY;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ScissortailAngles *)t->prevRot = *(ScissortailAngles *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
#ifdef VERSION_F2
    t->enemyFlags &= ~0x2100;
#endif
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = heading_to_target_aligned(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        r = VER(func_006295B0, func_0062E6E0)(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                VER(Scissortail_SetStepTimers, Scissortail_SetStepTimersF2)(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0 || VER(t->unkC37, gEnemySets[t->set].unk39) != 0) {
        t->enemyFlags |= 0x301;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006DE5C0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        accumulate_aligned_root_translation(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
#ifndef VERSION_F2
    if (t->unkC37 != 0) {
        t->shadow = 0;
    } else {
        t->shadow = 1;
    }
#endif
    VER(Scissortail_PitchToSlope, Scissortail_LeanWithFloor)(t);
    VER(Scissortail_KeepHidden, func_00630260)(t);
    if (t->posture == 1) {
        t->moveFlags |= 4;
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006DE6A8, t->unkCD8);
    if (t->posture != 0) {
        t->noFloor = 1;
    }
    /* match: steps 6 and 7, and 0xA and 0xB, as ranges; plain tests compile another way. */
    if (t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION &&
        VER((t->act[1] == 2 || (u32)(t->act[1] - 6) <= 1 || (u32)(t->act[1] - 0xA) <= 1 || t->act[1] == 0x10),
            (t->act[1] == 2 || t->act[1] == 6 || t->act[1] == 7)) &&
        t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            VER(func_00629C30, func_0062EDA0)(t);
            break;
        case 1:
            Scissortail_FollowSurfaceEdge(t);
            break;
        }
    }
    if (t->act[1] != VER(0xF, 0xB)) {
        step = t->posture;
        if (step != 2) {
            if (step == 1) {
                lowest = *(f32 *)&t->unkD1C[0xC] + 50.0f * t->scale[2];
                if (t->pos[1] < lowest) {
                    t->pos[1] = lowest;
                }
            }
            Scissortail_BuildMatrixAndMove(t);
        }
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
    if (VER(gOptionsScenario[0] != 6 && t->hp > 0, t->visible != 0) && t->def == 0) {
        flmatScale33(((FlBone **)t->model->blockTable)[41]->local[0], D_00239E34);
        flmatScale33(((FlBone **)t->model->blockTable)[42]->local[0], D_00239E34);
    }
}
