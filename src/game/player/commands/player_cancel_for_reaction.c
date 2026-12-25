// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > commands > player_cancel_for_reaction.c */
/* Drops what a character was doing so a reaction can start (File 1).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "game_player_commands_decls.h"

/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c. */
/* Drops what a character was doing so a reaction can start: no command is pending, the "script's command" status
   mark (bit 0x200000) comes off, and when a script held its controls (unkBD0, set when scripted reaction 0x2E starts)
   the buttons are let go. You see the character break off and react (to a hit, for example). Runs from
   Char_StartReaction and reaction 0 (the first entry of File 1's reaction table, D_006DDA80); also when a hit is
   reported over the network (Net_ReportHit) and when a person is sent to step 0x6F (Npc_CancelAndStartAction1Step6F).
   Name: worked out from what it does.

   How the games differ: File 2's copy is in commands_f2.c (status bit 0x1000).

   Games: File 1 only.
   Versions: Japanese. */
void Player_CancelForReaction(DrawObjFull *o) {
    gWorldState.commandPending = 0;
    o->status &= ~0x200000;
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}
