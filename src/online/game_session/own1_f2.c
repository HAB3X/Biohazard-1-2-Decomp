/* FILE 2 ONLY | online > game session > own1_f2.c */
/* File 2's own functions in the online game's part of the program (no File 1 twin). A function whose role is not
   known yet keeps its number name (func_ and its address).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "shared_decls.h"
#include "online_game_session_f2_decls.h"
#include "own1_f2_decls.h"

/* Used by the US and PAL code below only. */
extern u16 gMatchClearedRoom[];
char *Character_GetName(s32 kind);

/* func_007D4EC0: keeps two of the online option screen's values (the screen's own D_0062E298 and D_0062E299, passed in
   when the options are applied, apply_option_flags) in D_0024B540 and D_0024B541, for the online game to read back with
   func_007D4ED0. What the two options are is not known yet, so both functions keep their number names.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D4EC0(s8 first, s8 second) {
    D_0024B540 = first;
    D_0024B541 = second;
}

/* func_007D4ED0: gives back the two option values func_007D4EC0 kept, each lowered by 1 (so a kept 1 comes back as 0),
   the way a screen's choices counted from 1 become numbers counted from 0; why this pair needs it is not known yet. No
   decompiled code calls it yet.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D4ED0(s8 *first, s8 *second) {
    *first = D_0024B540 - 1;
    *second = D_0024B541 - 1;
}

/* MatchPlayer_GetCharacterName: gives the name of a player's character, as the online results screen writes the lines
   of the match's records (Result_FormatRecordLinesFromTexts, stubs_f2.c). In: flags, the player's details, a 2-byte
   number whose top part (its value divided by 4,096, 0 to 15) is the character's number. Numbers 8 and up (there are
   eight characters, 0 to 7) give character 0's name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *MatchPlayer_GetCharacterName(s32 flags) {
    u32 mode = (flags & 0xF000) >> 12;

    if (mode >= 8) {
        mode = 0;
    }
    return Character_GetName(mode);
}

/* MatchPlayer_ClearAll: wipes the record of the four players of an online game and the values kept with it, before a
   new game is set up. No caller was found in the C; File 2's lobby reaches it by its address.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MatchPlayer_ClearAll(void) {
    /* The four players' records (lbShop: 144 bytes, 36 for each player). */
    memset(lbShop, 0, JP_WEST_F2(0x90, 0xB0));
    /* Values kept with them that nothing decompiled reads yet (D_0024B53C, D_0024B538, D_0024B544), a block of 2,048
       bytes (D_008B4C40) that aq_leaf.c copies out whole, and the two option values func_007D4EC0 keeps. */
    D_0024B53C = 0;
    D_0024B538 = 0;
    memset(D_008B4C40, 0, 0x800);
    D_0024B544 = 0;
    D_0024B540 = 0;
    D_0024B541 = 0;
#ifdef NETFRONT_REGIONAL
    gMatchClearedRoom[0] = 0;
#endif
}
