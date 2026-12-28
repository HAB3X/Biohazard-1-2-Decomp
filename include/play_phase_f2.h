/* FILE 2 ONLY | include > play_phase_f2.h */
#ifndef PLAY_PHASE_F2_H
#define PLAY_PHASE_F2_H

#include "common.h"
#include "game.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern u8 D_491371[];               /* gGame.mapOpen as the frame began */
extern u8 D_0048C024[];             /* gGame.mapOpen, by its own address */
extern s16 D_0024ADA8;
extern u8 gFilesFromHddOption[];

s32 get_session_mode_byte(void);

#endif
