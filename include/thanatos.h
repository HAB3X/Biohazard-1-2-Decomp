/* BOTH GAMES | include > thanatos.h */
#ifndef THANATOS_H
#define THANATOS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;         /* 0xABC: door stand position */
    s32 savedYaw;       /* 0xAC8: door stand heading */
    s32 padACC;
    u8 link;            /* 0xAD0: door link id */
} ThanatosDoorLinkView;

/* The next point of its route (goalPos). */
typedef struct {
    u8 pad0[ENM_VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44 / 0xC60 */
} ThanatosGoalView;

extern void *D_0023BFF0;
extern u8 D_0023B2A8[8];
extern s16 D_0023B2B0[4];
extern s16 D_0023B2B8[4];
extern void (*gHitEffects[])(Thing *, s32);

#ifdef VERSION_F1
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 slot);
#endif
void Player_ClearFrameCounterD2C(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 flag, s32 val);
void get_angles_between_characters(DrawObjFull *a, DrawObjFull *b, s16 *out);
s32 Thanatos_IsInStrikeFrames(Thing *t);
void Thanatos_SetTurnToPoint(Thing *t, Vec3 *p, s16 rate);
#ifdef VERSION_F1
s32 func_006C4DA0(Thing *t);
#endif
s16 Enemy_RollWaitByDifficulty(Thing *t, u8 param);
void *Enemy_FindAttacker(Thing *t);
s32 Enemy_IsInView(Actor *t, f32 *pos, u32 halfFov);

/* match: empty parameter list passes Thing * as first word while agreeing with rooms_route_cursor.c. */
void Switch_SetUpFromZone();
s32 Switch_GetStatus(s32 id);
/* match: empty parameter list accepts Thing * or DrawObjFull * while agreeing with player_3.c. */
void Actor_ClearTrackRestartMarks();
/* match: empty parameter list preserves C89 u8 zero-extension while agreeing with thanatos_7_f1.c. */
void Thanatos_AdvanceRoute();
/* match: the function takes the yaw and time as u16; its callers here were built against this declaration. */
s32 Thanatos_SlideToSpot(Thing *t, Vec3 *dst, s32 targetYaw, s32 dur);
s32 read_zone_link_endpoint(u8 id, u8 *a, u8 *b, u8 *c);

void Thanatos_TurnAndWatchTarget(Thing *t);
void Thanatos_StaggerAndHold(Thing *t);
void Thanatos_OpenAndCrossDoor(Thing *t);
s8 Thanatos_GetRoomFloorBand(u16 room, f32 *pos);
s32 Thanatos_TakeHit(Thing *t);
void Thanatos_StepDoorBreakthrough(Thing *t);

/* Thanatos as its hit and watch steps see it. */
typedef struct {
    u8 pad0[0x10];
    s16 hitStop;        /* 0x10: hit-stop frame countdown */
    u8 pad12[0x11C - 0x12];
    void *hitBy;        /* 0x11C: object that struck Thanatos */
    u8 pad120[0x140 - 0x120];
    u8 hitStage;        /* 0x140: accumulated hit response class */
    u8 hitRow;          /* 0x141: hit callback table index */
    u8 pad142[0x1E2 - 0x142];
    u16 roomId;         /* 0x1E2: current room identifier */
    f32 targetDist;     /* 0x1E4: distance to gThanatosTarget */
    u8 pad1E8[ENM_VER(0xB1F, 0xB37) - 0x1E8];
    u8 hitSector;       /* 0xB1F / 0xB37: 45-degree hit sector around Thanatos */
    u8 padB20[VER(0xC24, 0xC41) - VER(0xB20, 0xB38)];
    u8 targetSlot;      /* 0xC24 / 0xC41: cached target slot index */
    u8 padC25[VER(0xC2A, 0xC47) - VER(0xC25, 0xC42)];
    u8 diffParam;       /* 0xC2A / 0xC47: difficulty timer scale selector */
    u8 padC2B[VER(0xC36, 0xC54) - VER(0xC2B, 0xC48)];
    u8 waitTimer;       /* 0xC36 / 0xC54: recovery delay countdown */
    u8 padC37[VER(0xC94, 0xCB0) - VER(0xC37, 0xC55)];
    u32 flagsC94;       /* 0xC94 / 0xCB0: Thanatos behavior flags */
} ThanatosHitView;

#endif
