/* FILE 1 ONLY | game > enemies > giant bee > update_f1.c */
/* The giant bee (enemy type 6), File 1: its update every frame and its set-up when it is placed in a room.

   Games: File 1 only.
   Versions: Japanese. */

#include "giant_bee.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

/* Sets up a giant bee when the room places it (action 0). It gets its hit shape, what it collides with, its ceiling
   height (400 or 600 game units in some scenarios, else from the room), its floor and its health. Then it starts:
   a bee of kind 1 comes down from above its point (action 1, step 13); a dead one lies on the floor, faded
   (action 4, step 0, piece 5); a hidden one waits in its hidden step (action 5); one on a wall or ceiling clings to
   the nearest wall and idles; one on the floor idles; one in the air wanders (action 1, step 11).

   When the game runs it: once, when the bee is placed. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_Init(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    Vec3 drop;
    Vec3 zero = { 0.0f };
    u8 floorKind;
    s32 sub;

    /* Drawn, no animation yet, hit shape 1, collides with 0x20FFFF. */
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    /* Its counters not named yet (unkC80, unkCE8, unkCFC, unk551, unkD5A) start at fixed values. */
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 0;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->shadowDef = NULL;
    t->hitShape = D_0023B090[1];
    t->postureQuat = *D_006F4C98[0]->src;
    t->quat = t->postureQuat;
    t->enemyFlags |= 0x44; /* 0x40: measures distance directly; 4 is not known yet */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    bee->unkCE8 = 0;
    bee->unkCFC = 0;
    /* The ceiling: 400 in scenario 0 and in scenario 0x29 (Decisions, Decisions) room 0x46, 600 in its room 0x3F, else
       the room's own ceiling height (D_0047092C). */
    if (gOptionsScenario[0] == 0) {
        bee->upperHeight = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0x46) {
        bee->upperHeight = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0x3F) {
        bee->upperHeight = 600.0f;
    } else {
        bee->upperHeight = D_0047092C[0];
    }
    /* The floor under it (floor kind 1 is looked up once more by itself). */
    Char_FindFloor(&t->actor, t->pos, 0xFF);
    if (t->floorKind == 1) {
        t->floorY = Coll_GetFloorHeight(t->pos, &floorKind, 1);
    }
    bee->lowerHeight = t->floorY;
    t->lookBone = 0x18;
    t->unk551 = 0x1D;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    bee->unkD5A = 1;
    t->posture = gEnemySets[t->set].posture;
    /* Kind 1: comes down from 400 units above its point, at full health. */
    if (t->unk_4 == 1) {
        t->act[0] = GIANT_BEE_ACT_MOVE;
        t->act[1] = 0xD;
        t->act[2] = 0;
        t->act[3] = 0;
        t->posture = 3;
        t->hp = gEnemySets[t->set].hp = t->maxHp;
        t->pos[1] = 400.0f + gGiantBeeHoverHeight[0];
    } else if (t->hp <= 0) {
        /* Dead: faded on the floor, or far below the room with no floor. drop is worked out and not used. */
        t->act[0] = GIANT_BEE_ACT_DOWN;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        drop.x = 0.0f;
        drop.y = -1000.0f;
        drop.z = 0.0f;
        Vec3_Add(&drop.x, &drop.x, t->pos);
        if (t->floorKind != FLOOR_KIND_NONE) {
            t->pos[1] = t->floorY;
        } else {
            t->pos[1] = -4000.0f;
        }
    } else if ((sub = t->unkC2B) != 0) {
        /* Hidden: its hidden step's motion (D_0023BFA0), not drawn. Code note: the test and the lookup are written
           this way so it rebuilds exactly. */
        GiantBee_PlayMotion(t, D_0023BFA0[(u8)sub], 0.0f);
        t->act[0] = GIANT_BEE_ACT_HIDDEN;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        return;
    } else {
        /* On a wall or ceiling: cling to the nearest wall and idle, or stand on the floor when there is none. */
        if (t->posture == 1 || t->posture == 2) {
            if (GiantBee_FindWall(&t->actor, &bee->refVec.x, &bee->contact.x) != 0) {
                Quat_AlignToAxis(bee->alignQuat, &bee->refVec.x, (s8)t->posture);
                if (t->posture == 1) {
                    Vec3_Add(t->pos, &bee->contact.x, &bee->refVec.x);
                    t->rot[1] = Geom_HeadingTo(&bee->refVec.x, &zero.x);
                }
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->noFloor = 1; /* it is not put on the floor */
                GiantBee_PlayMotion(t, 0, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else {
                t->posture = 0;
            }
        } else {
            /* the floor faces straight up */
            bee->refVec.x = 0.0f;
            bee->refVec.y = 1.0f;
            bee->refVec.z = 0.0f;
        }
        /* On the floor: idle. In the air: wander. */
        if (t->posture == 0) {
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, 0, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else if (t->posture == 3) {
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
            t->noFloor = 1; /* it is not put on the floor */
            GiantBee_PlayMotion(t, 2, 48.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1; /* online: send where it is and what it does */
}
