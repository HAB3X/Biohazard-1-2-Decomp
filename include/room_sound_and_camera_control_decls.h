/* BOTH GAMES | include > room_sound_and_camera_control_decls.h */
#ifndef ROOM_SOUND_AND_CAMERA_CONTROL_DECLS_H
#define ROOM_SOUND_AND_CAMERA_CONTROL_DECLS_H

#include "common.h"

extern s16 D_0023BDE0; /* how many are free */
extern s8 D_0023BE4C;
extern s8 D_0023BE48;

/* SUBMAIN.BIN's UnitNormalVectorCCW, by its address in each game: GAME.BIN has a function of its own with that
   name. */
s32 func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);
#ifdef VERSION_F2
s32 func_343630(const f32 *a, const f32 *b, const f32 *p, f32 *out);
#endif

#endif
