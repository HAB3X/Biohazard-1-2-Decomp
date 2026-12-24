/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_update_f1.c */
/* The giant spider's update, once a frame. File 1's copy. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "vu0.h"
#include "giant_spider_update_f1_decls.h"
#include "enums/act_giant_spider.h"


/* Runs the giant spider for one frame: keeps its floor and ceiling heights, remembers where it was, measures its
   target, answers a
   hit, runs its action, moves it by its motion, sets its collision sphere by how it clings, turns it onto the next
   surface while it walks, keeps it under the ceiling and on a wall 100 inside the floor and ceiling, and tells the
   other players when its action changed.
   File 1 only. */
void GiantSpider_Update(Thing *t) {
    SpiderWork *sp = (SpiderWork *)t;
    Thing *target;
    s32 result;

    sp->floorY = t->floorY;
    if (t->prevAct[0] == 0 && t->act[0] != 0) {
        sp->ceiling = D_0047092C[0];
        if (t->posture == 2) {
            t->pos[1] = sp->ceiling;
        }
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(SpiderRot4 *)t->prevRot = *(SpiderRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, (ActorHead *)target);
        t->targetAngle = (s16)GiantSpider_GetYawToPoint(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->timer3 > 0) {
        t->timer3--;
    }
    if (t->hitPending != 0) {
        result = Spider_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                GiantSpider_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006FD0C0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        GiantSpider_MoveByMotion(t);
    } else {
        memset(sp->vel, 0, sizeof(sp->vel));
    }
    if (t->posture == 1) {
        t->moveFlags |= 4;
    }
    if (t->posture == 0) {
        *(Vec4f *)t->sphere = *(Vec4f *)D_0023B0F0[0];
    } else {
        *(Vec4f *)t->sphere = *(Vec4f *)D_0023B0F4[0];
    }
    Spider_TiltToFloor(t);
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006FD148, sp->slots);
    if (t->posture != 0) {
        t->noFloor = 1;
    }
    if (t->act[0] == GIANT_SPIDER_ACT_MOVE && (t->act[1] == 1 || t->act[1] == 4) && t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            GiantSpider_TurnOntoWall(t);
            break;
        case 1:
            GiantSpider_FollowSurfaceEdge(t);
            break;
        case 2:
            GiantSpider_TurnOntoWall(t);
            break;
        }
    }
    if (t->posture == 2 && !(t->pos[1] <= sp->ceiling)) {
        t->pos[1] = sp->ceiling;
    }
    if (t->act[1] != 7) {
        if (t->posture == 1) {
            f32 y;
            if (t->pos[1] < (y = 100.0f + sp->floorY)) {
                t->pos[1] = y;
            } else if (!(t->pos[1] <= (y = sp->ceiling - 100.0f))) {
                t->pos[1] = y;
            }
        }
        GiantSpider_ApplyMovement(t);
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
    /* The test does nothing either way. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}
