/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > lobby_values_for_other_parts.c */
/* NETWK.BIN: small values the lobby hands to other parts of the game: the match time limit, the lobby flags and the
   room's member data.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "lobby_values_for_other_parts_decls.h"

#ifdef VERSION_F2
/* Lobby_GetTimeLimit: gives the time limit of an online game, counted in frames. In: arg0, where to put it.
   Games: File 2 only.
   Versions: Japanese. File 1 always gives 54,000 frames (0xD2F0: 15 minutes); File 2 gives the value the lobby set
   (D_0062E348). */
void Lobby_GetTimeLimit(s32 *arg0) {
    *arg0 = D_0062E348[0];
}
#else
/* Lobby_GetTimeLimit: gives the time limit of an online game, counted in frames. In: arg0, where to put it.
   Games: File 1 JP/US only.
   Versions: Japanese. File 1 always gives 54,000 frames (0xD2F0: 15 minutes); File 2 gives the value the lobby set
   (D_0062E348). */
void Lobby_GetTimeLimit(s32 *arg0) {
    *arg0 = 0xD2F0;
}
#endif

#define MATCH(i) (((NetListedView *)w)->match[i])

/* Match_TakeRoomMembers: hands the list of players in a lobby room over to the game about to start.

   It empties the game's player list, adds each member of the room (with two values from the member's details, the
   name and a block of data), and keeps the room's three list settings and its rule for the game. In: w, the lobby's
   notes. func_823FD0 and func_823FF0 are the game-side functions that clear the list and add a player.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void Match_TakeRoomMembers(u8 *w) {
    s32 i;

    func_823FD0();
    for (i = 0; i < ((NetFrontWork *)w)->unk960; i++) {
        func_823FF0(i, MATCH(i).info[200], *(s8 *)&MATCH(i).info[202], (u8 *)MATCH(i).name, (u8 *)MATCH(i).unk288);
    }
    D_008B90A8[0] = ((NetListedView *)w)->unk1AC0;
    D_008B90AA[0] = ((NetListedView *)w)->unk1AC2;
    D_008B90A7[0] = ((NetListedView *)w)->unk1AC4;
    D_008B90AB[0] = ((NetFrontWork *)w)->unk6;
}

/* func_005BE100: gives one of two lobby settings: D_0062E6C9 when D_0062E6C8 is set, D_0062E6CA when not. What the
   settings are is not known, so the function keeps its address name.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s8 func_005BE100(void) {
    if (D_0062E6C8[0] != 0) {
        return D_0062E6C9[0];
    }
    return D_0062E6CA[0];
}

#ifndef VERSION_F2
/* func_005BE130: gives the lobby setting D_0062E6CB. What it is is not known, so the function keeps its address
   name.
   Games: File 1 JP/US only.
   Versions: Japanese. */
s8 func_005BE130(void) {
    return D_0062E6CB[0];
}
#endif
