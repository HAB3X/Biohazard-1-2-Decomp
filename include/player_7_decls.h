/* BOTH GAMES | include > player_7_decls.h */
#ifndef PLAYER_7_DECLS_H
#define PLAYER_7_DECLS_H

#include "common.h"
#include "motion.h"

void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Actor_StartMotionTrack(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
extern u16 gOptionsRoom[];
void play_other_room_character_sound(DrawObjFull *o, s32 a);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);

#endif
