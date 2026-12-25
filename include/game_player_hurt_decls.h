/* BOTH GAMES | include > game_player_hurt_decls.h */
#ifndef GAME_PLAYER_HURT_DECLS_H
#define GAME_PLAYER_HURT_DECLS_H

#include "common.h"

extern f32 D_00239DD8;
void Actor_DieVisibleB(DrawObjFull *o);
void Actor_DieVisible(DrawObjFull *o);
void Char_StepStruck(DrawObjFull *o);
#ifdef VERSION_F2
/* File 2's knock-down: Char_KnockDown with a second argument. */
void Char_KnockDownF2(DrawObjFull *o, s32 a);
#endif
void Actor_DieHiddenLoud(DrawObjFull *o);
void Actor_DieHiddenLoudB(DrawObjFull *o);
void Actor_DieHiddenLoudC(DrawObjFull *o);
s32 tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(DrawObjFull *o);
void Char_StepDeathFall(DrawObjFull *o);
void Char_StepDead(DrawObjFull *o);
void Char_RemoveDeadFromGame(DrawObjFull *o);
void Player_DieAsIfHitFromBehind(DrawObjFull *o);
void request_random_actor_sound_variant(DrawObjFull *o);

#endif
