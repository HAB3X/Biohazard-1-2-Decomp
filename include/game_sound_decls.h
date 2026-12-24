/* BOTH GAMES | include > game_sound_decls.h */
#ifndef GAME_SOUND_DECLS_H
#define GAME_SOUND_DECLS_H

#include "common.h"
#include "common.h"
#include "game_sound_file_types.h"
#include "npc.h"
#include "thing.h"

extern u16 D_23AAE8[4];
extern u16 gFrameCounter;          /* the frame counter */
void Sound_PlayFootstep(s32 frame, Thing *t, s32 kind, f32 speed);
extern Npc *gNpcList;
extern s16 D_23AAE0[4];
extern DropKey *D_0023AB08;
void ModelTask_MoveByKeysThenFlag();
extern Vec3 D_006DA790;

#endif
