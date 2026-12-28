/* FILE 2 ONLY | include > weapon_update_held_flame_f2.h */
#ifndef WEAPON_UPDATE_HELD_FLAME_F2_H
#define WEAPON_UPDATE_HELD_FLAME_F2_H

#include "rwork.h"
#include "common.h"
#include "effect.h"
#include "vu0.h"

/* The flame of a held weapon. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[0x34];
    u16 id;             /* 0x36 */
    u8 unk38[0x1C0 - 0x38];
    Mat44 mtx;          /* 0x1C0 */
    Vec3 at;            /* 0x200 */
    u8 unk20C[0x22C - 0x20C];
    Vec3 scale;         /* 0x22C */
    s16 fade;           /* 0x238 */
    u8 unk23A[2];
    s32 flags;          /* 0x23C */
    u8 slot;            /* 0x240 */
} HeldFlame;

/* A player, as far as its action. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x1E2 - 0xC];
    u16 room;           /* 0x1E2 */
    u8 unk1E4[0x1100 - 0x1E4];
} FlameHolder;

/* An item of the room, as far as its weapon. */
typedef struct {
    u16 v;
    u8 unkU[58];
} RoomItemWeapon;

/* The parts of the flame and their pictures. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} FlamePartSlots;

extern FlameHolder gPlayers[];
extern RoomItemWeapon D_003967F8[];
extern u16 D_3137BC[];

void Light_SpawnActionFlash();
void create_orange_light_task();
u16 random_number();
void request_actor_sound_or_class1_remap();
s32 Eff_SampleChildTrack();
void Effect_ReleaseParts();
s32 Effect_Free();
void Effect_AdjustPartFade(RenderWork *, f32);

void Weapon_UpdateHeldFlame(Obj250L *e);

#endif
