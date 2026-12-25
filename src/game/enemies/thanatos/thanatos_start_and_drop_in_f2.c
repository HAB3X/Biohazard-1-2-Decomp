// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_start_and_drop_in_f2.c */
/* Thanatos in File 2: his start, and how he drops into a room. */

#include "common.h"
#include "enums/scenario.h"
#include "thanatos_start_and_drop_in_f2.h"

/* Starts him as his set says: in the room, waiting to drop in, to come in, or hidden.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_Init(ActorF2 *o) {
    ThanatosWork *w = (ThanatosWork *)o;

    o->enemyFlags &= ~0x20;
    o->target = gThanatosTarget = (ActorF2 *)&gPlayers[Enemy_FindFirstPlayerInPlay(o)];
    o->unkD3D = 0;
    o->unkD84 = 0;
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], o->mtx);
    o->visible = 0;
    o->castsShadow = 0;
    w->unkD62 = 1;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->timer0 = 60 / gFrameStep * gEnemySetsStartDelay[o->set].v;
    o->timer0 = 180 / gFrameStep;
    o->enemyFlags |= 0x201;
    o->unkBF6 = 0x71C;
    o->unkBF8 = 0x71C;
    w->unkD6A = 1;
    w->stuck = 0;
    switch (o->unkC48) {
    case 0:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        break;
    case 1:
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer0 = 10;
        gEnemySets[o->set].pos[0] = 4800;
        gEnemySets[o->set].pos[1] = 0;
        gEnemySets[o->set].pos[2] = 8700;
        break;
    case 2:
        o->act[0] = 9;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        break;
    case 3:
        o->act[0] = 9;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        break;
    case 4:
        Thanatos_Hide(o);
        break;
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        break;
    }
    Thanatos_SetMotion((Thing *)o, 0, 0, 0.0f, 0.0f);
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    o->unkD83 = 0;
    o->unkCB6 = o->unkCB7 = 0;
    o->targetIndex = 0;
    o->maxHp = o->hp;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < ((AnimsPer *)o->anims)->per; gSharedLoopCounter++) {
        ((Thing *)o)->layers[gSharedLoopCounter].unk10[0xB] = 0;
    }
    w->unkD49 = 8;
    w->unkD5B = 12;
    o->shadowDef = D_00707D70[0];
    o->hitShape = D_24A320[0];
    *(FourFloats *)o->unkC8C = *D_007350EC[0][0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 16;
    o->lookBone = 22;
    o->unkCA0 = 1;
}
