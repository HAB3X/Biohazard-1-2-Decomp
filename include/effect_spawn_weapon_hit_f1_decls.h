/* FILE 1 ONLY | include > effect_spawn_weapon_hit_f1_decls.h */
#ifndef EFFECT_SPAWN_WEAPON_HIT_F1_DECLS_H
#define EFFECT_SPAWN_WEAPON_HIT_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "weapon_hit_effects.h"

#define WEAPON_HIT_ROWS 68          /* weapon kinds the hit table has a row for */
extern Vec3 gBulletHitOffset;   /* how far the spot of a bullet's hit is moved, seen from the hit's own turn */
extern s16 gWeaponHitEffects[];            /* the hit effect of each weapon kind (WEAPON_HIT_*) */
#define FOG_FLASH_KIND 0x1D         /* Obj250L.kind of the fog that lights up (Effect_UpdateFogFlash) */
void Effect_UpdateFogFlash(Obj250L *p);
void Effect_UpdateWithRandomPartRoll(Obj250L *p);
Obj250L *Effect_SpawnStandard();
Obj250L *Effect_Spawn();
Obj250L *Effect_FindFirstOfKind(s32 kind);
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
#endif
