/* BOTH GAMES | include > game_phases_decls.h */
#ifndef GAME_PHASES_DECLS_H
#define GAME_PHASES_DECLS_H

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "src/game/game_flow/room_change/game_phases.h"

extern u16 D_0023BBA0;
extern GameState *D_0023BEA0;
extern s32 D_0023BE9C;
extern u8 D_0023C290;
extern s8 D_0048C029[];
extern u8 gPeerCharacters[];
void func_822300(void);
s32 func_822330(void);
s32 refresh_joined_player_flags(void);
s32 count_nonempty_peer_roster_slots(void);
void save_players_to_boot_info(s32 a);
extern u8 D_0048BF89[];
extern u8 D_0048BF8B[];

#endif
