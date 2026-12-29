/* BOTH GAMES | include > weapon_update_held_flame_f1_decls.h */
#ifndef WEAPON_UPDATE_HELD_FLAME_F1_DECLS_H
#define WEAPON_UPDATE_HELD_FLAME_F1_DECLS_H

#include "common.h"
#include "object.h"
#include "effect.h"
#include "effect_parts.h"
#include "rwork.h"
#include "thing.h"
#include "vu0.h"

/* The effect's parts and their numbers. */
typedef struct {
    s16 ids[16];
    ChildTrackPart *parts[16];
} EffectPartTab;

/* An item, as far as an effect on it needs. */
typedef struct {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 pad02[0x36 - 2];
    u16 id;                 /* 0x036 */
    u8 pad38[0x1C0 - 0x38];
    Mat44 mat;              /* 0x1C0 */
    Vec3 muzzle;            /* 0x200 */
    u8 pad20C[0x22C - 0x20C];
    Vec3 scale;             /* 0x22C */
    s16 alpha;              /* 0x238 */
    u8 pad23A[2];
    s32 flags;              /* 0x23C */
    u8 item;                /* 0x240: its item slot */
} BoundItemView;

/* Who holds an item slot: 1 to 4 a player, 0 nobody, more an NPC. */
typedef struct {
    u16 v;
    u8 unk2[0x3A];
} ItemSlotOwner;

extern ItemSlotOwner D_003967F8[];
extern DrawObjFull gPlayers[];

u16 random_number(s32 n);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void create_orange_light_task(Thing *owner, Vec3 *pos);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 se);
void Effect_AdjustPartFade(RenderWork *e, f32 delta);
s32 Effect_Free(Obj250L *p);

void Weapon_UpdateHeldFlame(Obj250L *e);

#endif
