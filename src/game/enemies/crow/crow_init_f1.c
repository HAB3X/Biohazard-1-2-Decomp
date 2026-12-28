/* FILE 1 ONLY | game > enemies > crow > crow_init_f1.c */
/* How File 1 sets up a crow. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "crow.h"
#include "enemy_update.h"
#include "model.h"
#include "crow_init_f1_decls.h"
#include "enums/act_crow.h"
#include "enums/floor_kind.h"
#include "enemy_knock.h"


/* Starts a step of an action, from its first part.
   File 1 only. */
static inline void start_step(Thing *t, s32 action, s32 step) {
    t->act[0] = action;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Action 0 of the crow: sets it up as it appears, by what its enemy set remembers. Runs once.
   - One that is already dead lies down (the last part of being down) on the floor below it, or 2000 units down, out of
     sight, when there is none within 1000 units.
   - One with a hidden step (from its enemy set) waits at that step of action 5.
   - The others stand on the floor when they are on it (move step 0), else fly (move step 8, motion 7 from frame 20).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_Init(Thing *t) {
    f32 to[3];
    Vec3 from;
    u8 kind;
    f32 floorY;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->shadowDef = NULL;
    t->hitShape = D_0023AC6C[0];
    *(Vec4f *)&t->postureQuat = **D_006F4C94[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 4;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    ENEMY_KNOCKS(t)[0].state = 0;
    ENEMY_KNOCKS(t)[1].state = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->unkD27 = 1;
    t->lookBone = 10;
    t->unk551 = 2;
    t->timer3 = 0;
    if (gEnemySets[t->set].dead & 3) {
        t->act[0] = CROW_ACT_DOWN;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        to[1] = -1000.0f;
        to[0] = 0.0f;
        to[2] = 0.0f;
        Vec3_Add(to, to, t->pos);
        from = *(Vec3 *)t->pos;
        from.y += 100.0f;
        if (Coll_IsLineBlocked(&from.x, to, 0xFF, FLOOR_KIND_WATER) == 1) {
            t->pos[1] = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        } else {
            t->pos[1] = -2000.0f;
        }
    } else {
        *(Vec3 *)((CrowChaseFlyView *)t)->savedPos = *(Vec3 *)t->pos;
        if (t->hiddenStep == 0) {
            to[1] = -1000.0f;
            to[0] = 0.0f;
            to[2] = 0.0f;
            Vec3_Add(to, to, t->pos);
            from = *(Vec3 *)t->pos;
            from.y += 100.0f;
            if (Coll_IsLineBlocked(&from.x, to, 0xFF, FLOOR_KIND_WATER) == 1) {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
                if (!(t->pos[1] < floorY + 1.0f)) {
                    Crow_SetMotion(t, 7, 20.0f);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t);
                    start_step(t, CROW_ACT_RUN_MOVE_ACTION, 8);
                    t->noFloor = 1;
                } else {
                    Crow_SetMotion(t, 0, 0.0f);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t);
                    start_step(t, CROW_ACT_RUN_MOVE_ACTION, 0);
                    t->noFloor = 0;
                }
            } else {
                Crow_SetMotion(t, 7, 20.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                start_step(t, CROW_ACT_RUN_MOVE_ACTION, 8);
                t->noFloor = 1;
            }
        } else {
            /* match: written out, not through start_step: that way the code is one instruction shorter. */
            t->act[0] = CROW_ACT_WAITING;
            t->act[1] = t->hiddenStep;
            t->act[2] = 0;
            t->act[3] = 0;
            Crow_SetMotion(t, 0, 0.0f);
            t->unkD27 = 0;
            return;
        }
    }
    Crow_StartStepTimers(t);
    t->tellOthers = 1;
}
