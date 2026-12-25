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
/* Drops what a character was doing so a reaction can start: no command is pending, status bit 0x200000 (a script's
   command) is cleared, and when a script held its controls (unkBD0) the buttons are let go. Runs from
   Char_StartReaction and reaction 0 (table D_006DDA80). Name: worked out from what it does.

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
