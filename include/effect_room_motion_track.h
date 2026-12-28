/* BOTH GAMES | include > effect_room_motion_track.h */
#ifndef EFFECT_ROOM_MOTION_TRACK_H
#define EFFECT_ROOM_MOTION_TRACK_H

#include "common.h"
#include "effect.h"
#include "vu0.h"

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void play_bank_12_sound_when_tagged(void *owner, s32 snd, f32 *pos);
void Effect_UpdateSimple(Obj250L *p);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void Effect_SetTint(Obj250L *e, f32 r, f32 g, f32 b);
void Eff_SpawnJitterBurst7B(void *owner, f32 *pos, s32 count, s32 mode);

void Effect_UpdateRoomMotionTrack(Obj250L *e);

#endif
