/* FILE 2 ONLY | online > game session > own1_f2.c */
/* File 2's own functions in the online game's part of the program (no File 1 twin). A function whose role is not
   known yet keeps its number name (func_ and its address).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "shared_decls.h"
#include "online_game_session_f2_decls.h"
#include "own1_f2_decls.h"
char *Character_GetName(s32 kind);

/* func_007D4EC0: keeps two of the online option screen's values (D_0062E298 and D_0062E299 there, given in by
   option_screen_f2.c) for the online game to read back with func_007D4ED0. What the two options are is not known
   yet, so both functions keep their number names.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D4EC0(s8 first, s8 second) {
    D_0024B540 = first;
    D_0024B541 = second;
}

/* func_007D4ED0: gives back the two option values func_007D4EC0 kept, each lowered by 1 (so a kept 1 comes back
   as 0). No decompiled code calls it yet.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D4ED0(s8 *first, s8 *second) {
    *first = D_0024B540 - 1;
    *second = D_0024B541 - 1;
}

/* MatchPlayer_GetCharacterName: gives the name of a player's character, for the lines of the online game's
   records (stubs_f2.c). In: flags, the player's details; its fourth hex digit (flags & 0xF000) is the character's
   number. Numbers 8 and up (there are eight characters, 0 to 7) give character 0's name.
   Games: File 2 only.
   Versions: Japanese. */
char *MatchPlayer_GetCharacterName(s32 flags) {
    u32 mode = (flags & 0xF000) >> 12;

    if (mode >= 8) {
        mode = 0;
    }
    return Character_GetName(mode);
}

/* MatchPlayer_ClearAll: wipes the record of the four players of an online game and the values kept with it, before
   a new game is set up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MatchPlayer_ClearAll(void) {
    /* The four players' records (lbShop: 0x90 bytes, 0x24 for each player). */
    memset(lbShop, 0, 0x90);
    /* Values kept with them that nothing decompiled reads yet, a block of 0x800 bytes (2 KB) that aq_leaf.c copies
       out whole, and the two option values func_007D4EC0 keeps. */
    D_0024B53C = 0;
    D_0024B538 = 0;
    memset(D_008B4C40, 0, 0x800);
    D_0024B544 = 0;
    D_0024B540 = 0;
    D_0024B541 = 0;
}
