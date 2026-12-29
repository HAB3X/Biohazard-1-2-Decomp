/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > lobby_values_for_other_parts.c */
/* NETWK.BIN: small values the lobby hands to other parts of the game: the match time limit, the lobby flags and the
   room's member data. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "lobby_values_for_other_parts_decls.h"

#ifdef VERSION_F2
/* Lobby_GetTimeLimit: gives the lobby's idle limit, how long you may sit in the lobby without pressing a button, in
   frames (30 a second). FrontEnd_WaitTimers counts it down once a frame, starts it again on any button press, and
   leaves the lobby (screen 3) when it runs out. In: arg0, where to put it. File 2's copy gives the value the lobby set
   (D_0062E348); File 1's always gives 30 minutes. */
void Lobby_GetTimeLimit(s32 *arg0) {
    *arg0 = D_0062E348[0];
}
#else
/* Lobby_GetTimeLimit: gives the lobby's idle limit, how long you may sit in the lobby without pressing a button, in
   frames (30 a second). FrontEnd_WaitTimers counts it down once a frame, starts it again on any button press, and
   leaves the lobby (screen 3) when it runs out. In: arg0, where to put it. File 1's copy always gives 54,000 frames
   (0xD2F0: 30 minutes); File 2's gives the value the lobby set. */
void Lobby_GetTimeLimit(s32 *arg0) {
    *arg0 = 0xD2F0;
}
#endif

#define MATCH(i) (((NetListedView *)w)->match[i])

/* Match_TakeRoomMembers: hands the list of players in a lobby room over to the game about to start.

   It empties the game's player list, adds each member of the room (MatchPlayer_Set's inputs: the member's code and
   coded mark, bytes 200 and 202 of the member's details, then their user id and handle), and keeps for the game this
   player's chosen entry (gMatchEntryId, gMatchEntryKind, gMatchEntrySub: the values the login sends as the player's id,
   kind and sub, at the lobby notes' 0x1AC0, 0x1AC2 and 0x1AC4) and the room's rule (gMatchRule). The member count is
   the notes' 0x960. In: w, the lobby's notes. It calls the online program's Lb_shop_init (clear the list) and
   MatchPlayer_Set (add a player) by their addresses, func_823FD0 and func_823FF0.

   Runs when the lobby leaves for a game, just before the game starts. */
void Match_TakeRoomMembers(u8 *w) {
    s32 i;

    func_823FD0();
    for (i = 0; i < ((NetFrontWork *)w)->unk960; i++) {
        func_823FF0(i, MATCH(i).info[200], *(s8 *)&MATCH(i).info[202], (u8 *)MATCH(i).id, (u8 *)MATCH(i).handle);
    }
    /* This player's chosen entry and the room's rule, for the game and for the next login. */
    gMatchEntryId[0] = ((NetListedView *)w)->unk1AC0;
    gMatchEntryKind[0] = ((NetListedView *)w)->unk1AC2;
    gMatchEntrySub[0] = ((NetListedView *)w)->unk1AC4;
    gMatchRule[0] = ((NetFrontWork *)w)->unk6;
}

/* func_005BE100: gives one of two lobby settings, bytes of the lobby's notes: D_0062E6C9 when D_0062E6C8 is set,
   D_0062E6CA when not. What the settings are is not known, so the function keeps its address name. Called when a game
   starts from the lobby. */
s8 func_005BE100(void) {
    if (D_0062E6C8[0] != 0) {
        return D_0062E6C9[0];
    }
    return D_0062E6CA[0];
}

#ifndef VERSION_F2
/* func_005BE130: gives the lobby setting D_0062E6CB, the byte after func_005BE100's three. What it is is not known, so
   the function keeps its address name. Called when a game starts from the lobby. */
s8 func_005BE130(void) {
    return D_0062E6CB[0];
}
#endif
