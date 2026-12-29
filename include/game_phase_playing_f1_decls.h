/* FILE 1 ONLY | include > game_phase_playing_f1_decls.h */
#ifndef GAME_PHASE_PLAYING_F1_DECLS_H
#define GAME_PHASE_PLAYING_F1_DECLS_H

#include "common.h"

extern u32 gCtrl[];             /* buttons pressed this frame (unsized: not $gp-relative) */
extern u32 D_00306500[];        /* buttons held */
s32 Game_IsScenarioEnding(void);

#endif
