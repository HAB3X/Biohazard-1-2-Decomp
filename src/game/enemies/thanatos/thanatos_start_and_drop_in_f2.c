// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_start_and_drop_in_f2.c */
/* Thanatos in File 2: his start, and how he drops into a room. */

#include "common.h"
#include "enums/scenario.h"
#include "enums/act_thanatos.h"
#include "thanatos_start_and_drop_in_f2.h"

/* Action 0, step 0: sets Thanatos up as he appears: his target is the first player in play, his steps and timers are
   cleared, and his enemy set's hidden step says how he starts:
   - 0: standing in the room, waiting;
   - 1: about to leap down into the room (step 1 of this action) after ten frames; his set gets the fixed place he comes
     down at;
   - 2, 3: coming into the room, step 0 or 1;
   - 4: hidden, in another room;
   - any other: waiting, from part 1.
   Then come his resting motion, full health (what he has now), shadow, hit places and collision.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_Init(Thing *t) {
    ThanatosWork *w = (ThanatosWork *)t;

    t->enemyFlags &= ~0x20;
    t->target = gThanatosTarget = (ActorF2 *)&gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    ((ActorF2 *)t)->unkD3D = 0;
    t->onRoute = 0;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 0;
    t->castsShadow = 0;
    w->unkD62 = 1;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    /* match: the original works out the set's start delay and then overwrites it with 3 seconds at once; without the
       first line the code is 14 instructions shorter. */
    t->timer0 = 60 / gFrameStep * gEnemySets[t->set].startDelay;
    t->timer0 = 180 / gFrameStep;
    t->enemyFlags |= 0x201;
    t->turnSpeed = 0x71C;
    t->turnSpeed2 = 0x71C;
    w->unkD6A = 1;
    w->stuck = 0;
    switch (t->hiddenStep) {
    case 0:
        t->act[0] = THANATOS_ACT_WAIT;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 1;
        t->castsShadow = 1;
        break;
    case 1:
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = NO_HIT_FOREVER;
        t->timer0 = 10;
        gEnemySets[t->set].pos[0] = 4800;
        gEnemySets[t->set].pos[1] = 0;
        gEnemySets[t->set].pos[2] = 8700;
        break;
    case 2:
        t->act[0] = THANATOS_ACT_COME_INTO_ROOM;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = NO_HIT_FOREVER;
        break;
    case 3:
        t->act[0] = THANATOS_ACT_COME_INTO_ROOM;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = NO_HIT_FOREVER;
        break;
    case 4:
        Thanatos_Hide(t);
        break;
    default:
        t->act[0] = THANATOS_ACT_WAIT;
        t->act[1] = 0;
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1;
        t->castsShadow = 1;
        break;
    }
    Thanatos_SetMotion(t, 0, 0, 0.0f, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    ((ActorF2 *)t)->unkD83 = 0;
    t->node = t->nextNode = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < t->anims->per; gSharedLoopCounter++) {
        t->motionTracks[gSharedLoopCounter].keepMotion = 0;
    }
    w->unkD49 = 8;
    w->unkD5B = 12;
    t->shadowDef = (void *)D_00707D70[0];
    t->hitShape = (void *)D_24A320[0];
    *(FourFloats *)&t->postureQuat = *D_007350EC[0][0];
    *(FourFloats *)t->sphere = *(FourFloats *)&t->postureQuat;
    *(FourFloats *)t->prevSphere = *(FourFloats *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 16;
    t->lookBone = 22;
    t->unkC84 = 1;
}
