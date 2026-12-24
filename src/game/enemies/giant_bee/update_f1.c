/* FILE 1 ONLY | game > enemies > giant bee > update_f1.c */
/* Per-frame update and room placement for the File 1 giant bee (type 6). */

#include "giant_bee.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

/* Places the giant bee in the room: sets its collision sphere, floor and ceiling bounds, posture alignment on walls or
   ceilings, or dead/hidden state from its enemy set, and seeds its initial action timers.
   File 1 only. */
void GiantBee_Init(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 drop;
    Vec3 zero = { 0.0f };
    u8 floorKind;
    s32 sub;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 0;
    t->enemyFlags |= 0x201;
    t->shadowDef = NULL;
    t->hitShape = D_0023B090[1];
    t->postureQuat = *D_006F4C98[0]->src;
    t->quat = t->postureQuat;
    t->enemyFlags |= 0x44;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    bee->unkCE8 = 0;
    bee->unkCFC = 0;
    if (gOptionsScenario[0] == 0) {
        bee->ceilingY = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0x46) {
        bee->ceilingY = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0x3F) {
        bee->ceilingY = 600.0f;
    } else {
        bee->ceilingY = D_0047092C[0];
    }
    Char_FindFloor(&t->actor, t->pos, 0xFF);
    if (t->floorKind == 1) {
        t->floorY = Coll_GetFloorHeight(t->pos, &floorKind, 1);
    }
    bee->floorY = t->floorY;
    t->lookBone = 0x18;
    t->unk551 = 0x1D;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    bee->unkD5A = 1;
    t->posture = gEnemySets[t->set].posture;
    if (t->unk_4 == 1) {
        t->act[0] = GIANT_BEE_ACT_MOVE;
        t->act[1] = 0xD;
        t->act[2] = 0;
        t->act[3] = 0;
        t->posture = 3;
        t->hp = gEnemySets[t->set].hp = t->maxHp;
        t->pos[1] = 400.0f + D_006FC1EC[0];
    } else if (t->hp <= 0) {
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
        /* match: testing (sub = t->unkC2B) != 0 then indexing with (u8)sub keeps andi 0xFF in the delay slot. */
        GiantBee_PlayMotion(t, D_0023BFA0[(u8)sub], 0.0f);
        t->act[0] = GIANT_BEE_ACT_HIDDEN;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    } else {
        if (t->posture == 1 || t->posture == 2) {
            if (GiantBee_FindWall(&t->actor, (Vec3 *)bee->normal,
                                                                                        (Vec3 *)bee->point) != 0) {
                Quat_AlignToAxis(bee->tilt, bee->normal, (s8)t->posture);
                if (t->posture == 1) {
                    Vec3_Add(t->pos, bee->point, bee->normal);
                    t->rot[1] = Geom_HeadingTo(bee->normal, &zero.x);
                }
                t->act[0] = GIANT_BEE_ACT_MOVE;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->noFloor = 1;
                GiantBee_PlayMotion(t, 0, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
            } else {
                t->posture = 0;
            }
        } else {
            bee->normal[0] = 0.0f;
            bee->normal[1] = 1.0f;
            bee->normal[2] = 0.0f;
        }
        if (t->posture == 0) {
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, 0, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        } else if (t->posture == 3) {
            t->act[0] = GIANT_BEE_ACT_MOVE;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
            t->noFloor = 1;
            GiantBee_PlayMotion(t, 2, 48.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1;
}
