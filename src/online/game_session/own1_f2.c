/* FILE 2 ONLY | online > game session > own1_f2.c */
/* File 2's own functions in this overlay (no File 1 twin). A function whose role is unknown keeps its address name.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "shared_decls.h"
#include "online_game_session_f2_decls.h"
#include "own1_f2_decls.h"
char *func_1C17D0(s32 kind);

/* func_007D4EC0: keeps two small numbers (in D_0024B540 and D_0024B541) for func_007D4ED0 to give back. What they
   are is not known, so the function keeps its address name.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D4EC0(s8 first, s8 second) {
    D_0024B540 = first;
    D_0024B541 = second;
}

/* func_007D4ED0: gives back the two numbers func_007D4EC0 kept, each lowered by 1.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D4ED0(s8 *first, s8 *second) {
    *first = D_0024B540 - 1;
    *second = D_0024B541 - 1;
}

/* func_007D66D0: gives the name for a setting held in bits 12 to 15 of a number (a value 0 to 15; 8 and above count
   as 0). The name comes from func_1C17D0. What the setting is has not been worked out.
   Games: File 2 only.
   Versions: Japanese. */
char *func_007D66D0(s32 flags) {
    u32 mode = (flags & 0xF000) >> 12;

    if (mode >= 8) {
        mode = 0;
    }
    return func_1C17D0(mode);
}

/* MatchPlayer_ClearAll: wipes the record of the four players of an online game, and the notes kept beside it, before
   a new game is set up.
   Games: File 2 only.
   Versions: Japanese. */
void MatchPlayer_ClearAll(void) {
    memset(lbShop, 0, 0x90);
    D_0024B53C = 0;
    D_0024B538 = 0;
    memset(D_008B4C40, 0, 0x800);
    D_0024B544 = 0;
    D_0024B540 = 0;
    D_0024B541 = 0;
}
