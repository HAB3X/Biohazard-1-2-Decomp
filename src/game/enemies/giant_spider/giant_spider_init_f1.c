/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_init_f1.c */
/* How File 1 sets up a giant spider. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "enemy_knock.h"
#include "giant_spider_init_f1_decls.h"
#include "enums/act_giant_spider.h"
#include "enums/scenario.h"


/* Action 0 of the giant spider: sets it up as it appears. Runs once.
   - Some rooms get a ceiling height here (500 in scenario 0, -1900 in room 37 of Decisions, Decisions); it goes in the
     room's own (D_0047092C) and in the spider's.
   - One placed on a wall or the ceiling (posture is not 0) finds the surface nearest to it and turns to stand on it,
     or stands on the floor when there is none.
   - One with no health, a running set timer (0xFF: not running) or a set marked dead lies on the floor with no health,
     in the down step it had: 2 if it was 2, else 5. The others start moving (move step 0).
   Then it starts its resting motion, and the other players are told (message 7).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_Init(Thing *t) {
    SurfaceWalker *w = (SurfaceWalker *)t;
    u8 kind;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023B0E8[0];
    t->hitShape = D_0023B0E8[1];
    *(Vec4f *)&t->postureQuat = *(Vec4f *)D_0023B0E8[2];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 0xC4;
    t->enemyFlags |= 0x201;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 3;
    t->lookBone = 3;
    ENEMY_KNOCKS(t)[0].state = 0;
    ENEMY_KNOCKS(t)[1].state = 0;
    if (gOptions.scenario == 0) {
        D_0047092C[0] = w->ceiling = 500.0f;
    } else if (gOptions.scenario == SCENARIO_DECISIONS_DECISIONS && gOptions.room == 37) {
        D_0047092C[0] = w->ceiling = -1900;
    }
    if (t->posture != SURFACE_FLOOR) {
        if (Spider_TraceNearestWall(t, w->normal, w->hit)) {
            Quat_AlignToAxis(w->tilt, w->normal, t->posture);
            if (t->posture == SURFACE_WALL) {
                Vec3_Add(t->pos, w->hit, w->normal);
            }
        } else {
            t->posture = SURFACE_FLOOR;
        }
    } else {
        w->normal[0] = 0.0f;
        w->normal[1] = 1.0f;
        w->normal[2] = 0.0f;
    }
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->hasGoal = 0;
    w->floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    if (t->hp <= 0 || gEnemySetTimer[t->set] != 0xFF || gEnemySets[t->set].dead == 1) {
        gEnemySets[t->set].posture = 0;
        t->posture = 0;
        t->act[0] = GIANT_SPIDER_ACT_DOWN;
        t->act[1] = t->downStep;
        t->act[2] = 5;
        t->act[3] = 0;
        t->hp = 0;
        if (t->act[1] != 2 && t->act[1] != 5) {
            t->act[1] = 5;
        }
    } else {
        t->act[0] = GIANT_SPIDER_ACT_MOVE;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        GiantSpider_SetStepTimers(t);
    }
    t->tellOthers = 7;
    GiantSpider_SetRestingMotion(t);
}
