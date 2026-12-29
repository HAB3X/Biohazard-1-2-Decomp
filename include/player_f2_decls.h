/* FILE 2 ONLY | include > player_f2_decls.h */
#ifndef PLAYER_F2_DECLS_H
#define PLAYER_F2_DECLS_H

#include "common.h"
#include "motion.h"

s32 Actor_StartMotionTrack(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start,
f32 blend);
extern s16 gDemoMusicState;
typedef struct {
    s16 v[16];
} TurnTable;
extern TurnTable D_00717620;

void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
s32 Char_CheckReload(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_RunAction(DrawObjFull *o);

#endif
