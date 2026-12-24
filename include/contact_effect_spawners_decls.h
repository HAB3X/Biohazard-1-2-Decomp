/* BOTH GAMES | include > contact_effect_spawners_decls.h */
#ifndef CONTACT_EFFECT_SPAWNERS_DECLS_H
#define CONTACT_EFFECT_SPAWNERS_DECLS_H

#include "common.h"
#include "thing.h"

extern s8 D_006D7BD0[][2];
extern u8 D_006DE4B7[];
Obj250L *Effect_Spawn();
Obj250L *Effect_SpawnStandard();
void Effect_SetDefaultTint(Obj250L *e);
void request_bank8_sound_at_pos(s32 bank, f32 *pos, s32 id);
#endif
