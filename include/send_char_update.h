/* BOTH GAMES | include > send_char_update.h */
#ifndef SEND_CHAR_UPDATE_H
#define SEND_CHAR_UPDATE_H

#include "char_update_msg.h"
#include "npc.h"
#include "object.h"
#include "player_action_30_descriptors_decls.h"
#ifdef VERSION_F2
#include "game_player_f2_decls.h"
#endif

extern Character gPlayers[];

u8 Player_GetVirusBandLocal(void);
f32 Player_GetVirusPercent(void);
DrawObjFull *Npc_FindInUseByModel(s32 i);
s32 get_first_room_owner(s32 room);
#ifdef VERSION_F2
s32 Char_NeedsPeriodicSync(DrawObjFull *t);
s32 Char_IsAiming(ActorD *a);
s32 get_session_mode_byte(void);
s32 roll_eight_chances(ActorD *a, u16 weapon, f32 chance);
#endif

#endif
