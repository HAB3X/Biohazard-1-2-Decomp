/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_f1.c */
/* The giant caterpillar (enemy type 10): its update each frame, and gliding to the pose another machine sent. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "caterpillar_init_f1.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Rot4;

extern Thing *D_0023BE64;               /* its target */
extern void (*D_006D7470[])(Thing *t);  /* its actions */

f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void activate_actor_animation_track_banks(void *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Caterpillar_TellOthersOfAction(Thing *t);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Caterpillar_SetMotion(Thing *t, f32 start, f32 blend, s32 motion, s32 unused);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GMutant_MoveByMotionStep(Thing *t);
void *memset(void *p, int c, int n);
s8 tick_actor_animation_tracks_candidate(void *t, f32 speed);

void Caterpillar_TellOthersOfAction(Thing *t);

/* Runs the caterpillar for a frame: remembers where it was, measures the distance to its target, answers a hit, runs
   its action and moves it, and tells the other players what it started.
   File 1 only. */
void Caterpillar_Update(Thing *t) {
    t->moveFlags = 0x14;
    t->noHitTimer = 0;
    t->unkC82 = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->rootMove[2] = 0;
    t->rootMove[1] = 0;
    t->rootMove[0] = 0;
    if ((D_0023BE64 = t->target) != NULL) {
        t->targetDist = Thing_GetPlayerDistance(t, D_0023BE64->kind);
    }
    if (t->act[0] == 1 || t->act[0] == 5) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    }
    if (t->hitPending != 0) {
        Caterpillar_TakeHit(t);
    }
    D_006D7470[t->act[0]](t);
    if (t->unkC82 == 0) {
        GMutant_MoveByMotionStep(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Caterpillar_TellOthersOfAction(t);
}

/* Action 7. Glides to the pose another machine sent over 20 frames, then takes its position, heading, action and
   timers.
   File 1 only. */
void Caterpillar_GlideToSentPose(Thing *t) {
    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        Caterpillar_SetMotion(t, 0.0f, 10.0f, 4, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}

/* Action 0. Initializes the caterpillar's target, world matrix, waiting or active posture, collision spheres, and
   animation track state, or hides it in action 4 when spawned dead.
   File 1 only. */
void Caterpillar_Init(Thing *t) {
    u8 kind;

    if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0x63;
        t->act[3] = 0;
        t->visible = 0;
        t->noHitTimer = 0xFF;
        t->hitShape = D_0023A840[1];
        return;
    }
    if (t->act[1] != 0) {
        if (gEnemySets[t->set].released != 0) {
            Caterpillar_ChooseMoveStep(t);
        }
        return;
    }
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->target = D_0023BE64 = (Thing *)&gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    switch (gEnemySets[t->set].hiddenStep) {
    case 0:
        t->act[1] = 1;
        Caterpillar_SetMotion(t, 0.0f, 0.0f, 0, 0);
        break;
    default:
        t->act[0] = 6;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->noFloor = 1;
        t->timer0 = (60 / gFrameStep) * gEnemySets[t->set].startDelay;
        t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);
        Caterpillar_SetMotion(t, 0.0f, 0.0f, 0xE, 0);
        break;
    }
    t->visible = 1;
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    t->unkCE6 = 0;
    t->enemyFlags = 0;
    t->enemyFlags |= 0x201;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    for (D_0023BE70 = 0; D_0023BE70 < ((u8 *)t->anims)[1]; D_0023BE70++) {
        t->motionTracks[D_0023BE70].unk1B = 0;
    }
    t->shadowDef = NULL;
    t->hitShape = D_0023A840[0];
    *(Vec4f *)&t->unkC70 = **D_006F4CA8[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0;
    t->lookBone = 0;
}
