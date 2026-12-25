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
   number in its lower 15 bits; its top mark (0x8000) set switches the flag on, clear switches it off; 0xFFFF is "no
   flag". The flags are gTimerRunningBits: one per scenario timer, set while that timer runs.
   When the game runs it: as a scene's text is shown (Text_DrawBankAndApplyFlags, display_at_most_two_indexed_resource).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Room_ApplyScriptFlagRow(s32 mode, s32 n) {
    u16 *p;
    s32 i;
    s32 v;
    s32 id;

    /* Code note: the three cases, in this order, rebuild the original's tests the same (match: the three cases, in
       this order, give the original's compare chain). */
    switch (mode) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        return;
    }
    /* The table's start: the first number of the room's message file says how far into the file it is. */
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

/* Switches timer flag n (gTimerRunningBits, set while scenario timer n runs) on (on not 0) or off. The scripts' timer
   commands (Scr_TimerOn, Scr_TimerOff), talks (Talk_ApplyFlags) and Room_ApplyScriptFlagRow use it.
   Name: worked out from what it does (first given by a fan's label list; the "spk bit" in it does not fit what it
   does).

   Games: Both games.
   Versions: Japanese. */
void set_or_clear_auxiliary_spk_bit(s32 n, s32 on) {
    if (on) {
        TimerRunningBit_Set(n);
    } else {
        TimerRunningBit_Clear(n);
    }
}
