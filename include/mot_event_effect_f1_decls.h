/* BOTH GAMES | include > mot_event_effect_f1_decls.h */
#ifndef MOT_EVENT_EFFECT_F1_DECLS_H
#define MOT_EVENT_EFFECT_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 unk0[0x1C];
    u8 *obj;            /* 0x1C */
    u8 unk20[0x3C - 0x20];
} HeldItem;

typedef struct {
    f32 ry;
    f32 rx;
    f32 dy;
    f32 ofs[3];
} MuzzleDef;            /* 0x18 */

extern MuzzleDef D_006D5C40[];
void Player_PutAwayHandItem(DrawObjFull *o);
extern HeldItem gRoomItems[];
void Effect_StartLocalFlight(DrawObjFull *o, void *mtx, s32 n);
void Effect_FollowParentAndPlaySound(void *e);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Effect_SpawnContactByKind(s32 a, Mat44 *m, f32 *pos, s32 b);
void create_random_surface_mark(DrawObjFull *o);
void Effect_StartOwnerEffect(void *owner, s32 mode);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 b);
void Effect_SpawnInZone(f32 *pos);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
#endif
