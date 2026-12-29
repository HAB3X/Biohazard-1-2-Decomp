/* FILE 2 ONLY | include > mot_event_effect_f2.h */
#ifndef MOT_EVENT_EFFECT_F2_H
#define MOT_EVENT_EFFECT_F2_H

#include "object.h"
#include "effect.h"
#include "common.h"
#include "vu0.h"
#include "game.h"
#include "contact_effect_offsets.h"

/* An item of the room, as far as its model. */
typedef struct {
    u8 unk0[0x1C];
    u8 *obj;            /* 0x1C */
    u8 unk20[0x3C - 0x20];
} HeldItemModel;

/* The place and turn of an effect. */
typedef struct {
    f32 f[16];
} EffectPlace;

/* A character's model, as far as the places of its bones. */
typedef struct {
    u8 unk0[0x820];
    EffectPlace *bones[];   /* 0x820 */
} BonedModel;

/* A character, as far as what its effects need. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 kind;            /* 0x03 */
    u8 unk4[0x34-4];
    BonedModel *model;  /* 0x34 */
    f32 pos[6];         /* 0x38 */
    f32 mtx[4];         /* 0x50 */
    u8 unk60[0xBB8-0x60];
    s32 status;         /* 0xBB8 */
    u8 unkBBC[0xC8C-0xBBC];
    u8 hand;            /* 0xC8C */
    u8 unkC8D[0xCB8-0xC8D];
    u16 weaponKind;     /* 0xCB8 */
} EffectMaker;

/* An effect that follows what is held. */
typedef struct {
    u8 unk0[0x24];
    EffectMaker *o;               /* 0x24 */
    u8 *obj;            /* 0x28 */
} HeldEffect;

extern HeldItemModel gRoomItems[];
extern u16 D_003137BA[];
extern u16 D_003137BC[];

s32 Motion_PassesFrame(DrawObjFull *, u8, f32, f32);
void Effect_SpawnContactByKind();
void create_random_surface_mark();
void func_00631C50();
void Effect_StartOwnerEffect();
void Eff_SpawnWaterSplash();
void Effect_SpawnWeaponCasing();
Obj250L *Effect_Spawn();
void Effect_StartFiveFlares();
void Effect_SpawnTintedAtSurface();
void flmatSetXYZ33(void *, f32, f32, f32);
void flmatMul2(void *, const void *);
void flmatGetTrans(void *, const void *);
void flmatMakeScale(void *, f32, f32, f32);
void Effect_FollowParentAndPlaySound();

void MotEvent_Effect(s32 frame, EffectMaker *o, u16 a, u16 b, u16 c, f32 speed);

#endif
