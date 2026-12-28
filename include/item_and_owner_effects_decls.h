/* BOTH GAMES | include > item_and_owner_effects_decls.h */
#ifndef ITEM_AND_OWNER_EFFECTS_DECLS_H
#define ITEM_AND_OWNER_EFFECTS_DECLS_H

#include "common.h"
#include "effect.h"

extern f32 D_00239CE8;
extern f32 D_00239D00;
extern f32 D_00239D04;
extern f32 D_00239D08;
extern f32 D_00239D0C;
extern f32 D_00239D10;
void Weapon_UpdateHeldFlame(Obj250L *p);
u8 Char_FindItemPlaceForUse(DrawObjFull *o, s32 slot, s32 kind);
void JointEffect_Update(DrawObjFull *p);

#endif
