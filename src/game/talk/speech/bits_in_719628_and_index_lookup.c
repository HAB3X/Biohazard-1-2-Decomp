// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > talk > speech > bits_in_719628_and_index_lookup.c */
/* Two small jobs for the room script (the list of commands that runs a room's events; each room has one, in a file
   named r000.evb and so on):
      - switching one of a row of on/off flags (gTimerRunningBits),
      - looking up which variant of the scene the current room uses.

   About the flags: the room script's "is timer N running" test reads them, which gave the row its name. Trigger zones
   and enemy placement switch them through the two functions below. The functions are still named after the row's place
   in memory (0x719628); they will be renamed when the files that call them are free to change.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"
#include "shared_decls.h"
#include "world_state.h"


/* Switches flag n on.

   When the game runs it: when a trigger zone or the enemy placement asks for it.
   In: n, the flag's number. Out: nothing.

   How it works: the flags are kept 32 to a word. n / 32 picks the word, and "1 << (n % 32)" is the one bit inside it;
   "|=" switches that bit on and leaves the rest.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void TimerRunningBit_Set(s32 n) {
    gTimerRunningBits[n / 32] |= 1 << (n % 32);
}

/* Switches flag n off. The same as TimerRunningBit_Set above, but "&= ~" switches the bit off.

   In: n, the flag's number. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void TimerRunningBit_Clear(s32 n) {
    gTimerRunningBits[n / 32] &= ~(1 << (n % 32));
}

/* Which variant of the scene the current room uses.

   When the game runs it: the main program asks when it loads a room's speech.
   In: nothing.
   Out: the variant's number, or -1 when the room script has no such table or the row asked for is more than one past
   its end. @bug (in the original game): the test is n < i, so the row just past the last one (the -1 end mark) gets
   through and is read from offset -1.

   How it works: the room script's header holds a table (entry 0x18) of rows; -1 ends it. The world state says which row
   is in use (speechRow). The row has one byte for each room.

   The name is an older guess; it stays because the main program calls the function by it.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Room_GetSpeechVariant(void) {
    u8 i; /* the row in use */
    u8 *script = gOptions.script; /* the room script */
    s32 n; /* how many rows the table has */
    s32 *table = ((s32 **)script)[0x18]; /* the table: where each row starts, counted from the start of the script */

    /* No table: no variant. */
    if (table == NULL) {
        return -1;
    }
    /* Count the rows up to the -1 that ends the table. */
    for (n = 0; table[n] != -1; n++) {
    }
    i = gWorldState.speechRow; /* the row the world state says is in use */
    /* A row more than one past the end: no variant (the end mark itself gets through; see @bug above). */
    if (n < i) {
        return -1;
    }
    /* The byte for the current room in that row. */
    return (script + table[i])[gOptions.room];
}
