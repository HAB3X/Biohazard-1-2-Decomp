/* BOTH GAMES | game > enemies > giant bee > giant_bee_update.c */
/* Runs one frame of the giant bee: updates target tracking, answers pending hits, dispatches the current action,
   clamps wall and ceiling height limits, commits its matrix, and sends any changed action online. */

#include "giant_bee_update_decls.h"

/* Runs one frame of the giant bee: updates target tracking, answers pending hits, dispatches the current action,
   clamps wall and ceiling height limits, commits its matrix, and sends any changed action online.
   Both games. */
void GiantBee_Update(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    f32 y;

    bee->floorY = t->floorY;
#ifdef VERSION_F2
    if (gOptionsScenario[0] == 0) {
        bee->ceilingY = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsRoom[0] == 0x46) {
        bee->ceilingY = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsRoom[0] == 0x3F) {
        bee->ceilingY = 600.0f;
    } else {
        bee->ceilingY = D_0047092C[0];
    }
#endif
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(BeeRot4 *)t->prevRot = *(BeeRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
#ifdef VERSION_F2
    t->visible = 1;
#endif
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && GiantBee_TakeHit(t) != 0) {
        GiantBee_SetStepTimers(t);
        Enemy_SendChangedMessage(t, 2);
    }
    t->unkC29 = t->posture;
    t->postureQuat = *D_006F4C98[0]->src;
    t->quat = t->postureQuat;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->enemyFlags &= ~0x108;
    D_006FC210[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        GiantBee_MoveByMotion(t);
    } else {
        memset(t->vel, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006FC1D8, bee->slots);
    if (t->posture != 0) {
        t->noFloor = 1;
    }
    if (t->act[0] == GIANT_BEE_ACT_MOVE && t->act[1] == 1 && t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            GiantBee_TurnOntoWall(t);
            break;
        case 1:
            GiantBee_FollowSurfaceEdge(t);
            break;
        case 2:
            GiantBee_TurnOntoWall(t);
            break;
        }
    }
    if (t->posture == 2 && t->pos[1] > bee->ceilingY) {
        t->pos[1] = bee->ceilingY;
    }
    if (!(t->act[0] == GIANT_BEE_ACT_MOVE && (t->act[1] == 7 || t->act[1] == 6))) {
        if (t->posture == 1) {
            y = bee->floorY + 50.0f;
            if (t->pos[1] < y) {
                t->pos[1] = y;
            } else if (t->pos[1] > (y = bee->ceilingY - 50.0f)) {
                t->pos[1] = y;
            }
        }
        GiantBee_CommitMovement(t);
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
}
