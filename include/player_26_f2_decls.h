/* FILE 2 ONLY | include > player_26_f2_decls.h */
#ifndef PLAYER_26_F2_DECLS_H
#define PLAYER_26_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "npc.h"

extern u32 gWeapons[][0x11];
s32 Enemy13_TakeHit();
void Char_SendUpdate(DrawObjFull *o, u8 kind);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Enemy_PickTarget(Thing *t, s32 a);
void Enemy_InitDifficultyTimer(Thing *t);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
s32 Char_NeedsPeriodicSync(DrawObjFull *t);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second);
extern NpcRecord gNpcRecords[];
void Session_SendMessage(s32 to, void *m, s32 kind, s32 a3);
extern Npc gNpcPool[10];
extern Npc *D_00386BA0[10];
extern s32 D_0023BE00;
extern s32 gNpcList;
extern s32 D_0023BDF8;
typedef struct {
    Vec3 v;
    f32 pad;
} Vec3Pad;
extern Vec3Pad D_007530B4[];

extern u8 gRoomCamerasCurrent[];
#endif
