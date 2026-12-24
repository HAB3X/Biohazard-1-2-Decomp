/* FILE 2 ONLY | include > script_update_f2.h */
#ifndef SCRIPT_UPDATE_F2_H
#define SCRIPT_UPDATE_F2_H

#include "common.h"

extern s32 D_007251A0[];    /* by difficulty: the frames after which the game is over */
extern u8 D_00308097[];     /* the difficulty */

void kill_player_actor(s32 a);
void Script_UpdateDelayedFlags(s32 arg);
void Script_RunThread(s8 thread);
void Room_ClearTextureAnimations(void);
void Zones_ClearKind11Bits(void);
void Script_Update(s32 arg);

#endif
