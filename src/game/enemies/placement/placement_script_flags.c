// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement_script_flags.c */
/* The on/off flags (gTimerRunningBits) that the room's message file switches when a scene starts.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"
#include "game_enemies_placement_decls.h"

void Room_ApplyScriptFlagRow(s32 mode, s32 n);

/* Switches up to eight flags, as one row of the table at the start of the room's message file says.

   In: mode, 2 to do nothing (0 and 1 do the same); n, the row. Out: nothing. Each of the row's eight entries is a flag
   number: with bit 15 set the flag is switched on, without it off; 0xFFFF is "no flag".

   Games: Both games.
   Versions: Japanese. */
void Room_ApplyScriptFlagRow(s32 mode, s32 n) {
    u16 *p;
    s32 i;
    s32 v;
    s32 id;

    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the three cases, in this
       order, give the original's compare chain. */
    switch (mode) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        return;
    }
    p = (u16 *)((u8 *)gOptions.message + *(u16 *)gOptions.message);
    p += n * 8;
    for (i = 0; i < 8; i++, p++) {
        v = *p;
        if (v != 0xFFFF) {
            id = v & 0x7FFF;
            if (v & 0x8000) {
                set_or_clear_auxiliary_spk_bit(id, 1);
            } else {
                set_or_clear_auxiliary_spk_bit(id, 0);
            }
        }
    }
}

/* Switches flag n on (on not 0) or off.

   Games: Both games.
   Versions: Japanese. */
void set_or_clear_auxiliary_spk_bit(s32 n, s32 on) {
    if (on) {
        TimerRunningBit_Set(n);
    } else {
        TimerRunningBit_Clear(n);
    }
}
