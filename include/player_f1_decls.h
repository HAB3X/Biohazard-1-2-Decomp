/* FILE 1 ONLY | include > player_f1_decls.h */
#ifndef PLAYER_F1_DECLS_H
#define PLAYER_F1_DECLS_H

#include "common.h"

s16 Char_GetHeldWeaponKind(DrawObjFull *o);
extern u8 gClaimHolders[];
extern s16 gClaimTimes[];
extern s16 gClaimCounts[];
void Session_SendMessage(s32 type, void *msg, s32 a, s32 b);
extern Thing *D_0023BE00;
extern Thing *gNpcList;
extern Thing *D_00386BA0[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
typedef struct {
    u8 pad0[0x22];
    u16 flags;
    u8 pad24[0x78 - 0x24];
} Actor78F;
typedef struct {
    Vec3 v[5];
} Pos5;
extern Actor78F gNpcRecords[];
extern Pos5 D_006FB800;

#endif
