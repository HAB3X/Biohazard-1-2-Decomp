/* FILE 1 ONLY | include > giant_spider_update_f1_decls.h */
#ifndef GIANT_SPIDER_UPDATE_F1_DECLS_H
#define GIANT_SPIDER_UPDATE_F1_DECLS_H

#include "ver.h"
#include "common.h"
#include "thing.h"
#include "crow_update.h"

typedef struct {
    s16 v[4];
} SpiderRot4;

typedef struct {
    u8 thing[0xC0];
    f32 vel[3];             /* 0xC0: how far it moved this frame */
    u8 padCC[ENM(0xCD8) - 0xCC];
    u8 slots[0x10];         /* 0xCD8 */
    u8 padCE8[0xD28 - 0xCE8];
    f32 ceiling;            /* 0xD28: the ceiling's height, from D_0047092C when it starts */
    f32 floorY;             /* 0xD2C: the floor's height, kept for the climb limits */
} SpiderWork;

extern f32 D_0047092C[];
extern void (*D_006FD0C0[])(Thing *t); /* its actions */
extern f32 *D_0023B0F0[];
extern f32 *D_0023B0F4[];   /* the collision sphere on a wall or ceiling */
extern u8 D_006FD148[];
f32 Enemy_MeasureTargetDistance(Thing *t, ActorHead *target);
s16 GiantSpider_GetYawToPoint(Thing *t, f32 *target);
void Enemy_DecayKnockDown(Thing *t);
s32 Spider_TakeHit(Thing *t);
void GiantSpider_SetStepTimers(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 se);
void GiantSpider_MoveByMotion(Thing *t);
void *memset(void *p, s32 c, u32 n);
void Spider_TiltToFloor(Thing *t);
void Enemy_AddToPushList(Thing *t);
void Enemy_RunKnockbacks();
void GiantSpider_TurnOntoWall(Thing *t);
void GiantSpider_FollowSurfaceEdge(Thing *t);
void GiantSpider_ApplyMovement(Thing *t);
s32 is_session_submode_1_or_2(void);
#endif
