/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lb_bz23.c */
/* NETWK.BIN: the lobby servers already tried, and the restart of the lobby's screens.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_bz23.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "lb_bz23_decls.h"


/* Notes that the lobby server just tried did not work, so the next try picks another ("Ng" is "no good"; the name is
   Monster Hunter's). It adds the first 20 bytes of the chosen account's record (gChosenAccount: the account screens
   copy the picked account there, its name first) to the list of ones that failed (gBadLobbyServers;
   gBadLobbyServerCount counts them). The list holds 10; later ones are not kept. Runs when the connection is lost and
   the lobby goes to its connection-lost screens (enter_screen_mode).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005B5D70
void cnLbc_Set_NgServerId(void) {
    /* Room in the list (10 at most): add this one. */
    if (gBadLobbyServerCount < 0xA) {
        memcpy(gBadLobbyServers[gBadLobbyServerCount], gChosenAccount, 0x14);
        gBadLobbyServerCount++;
    }
}

/* Lobby_StartOver: takes the player back to the start of the online lobby after the link to the lobby server is lost
   or dropped on purpose. It resets the connection, stops the lobby's per-frame jobs, wipes the lobby screens' notes
   (0xB8B4 bytes in File 1, 0x79F4 in File 2), goes to lobby screen 3, the screen that connects to the lobby
   server again, and clears any fade of the screen (FrontEnd_ClearFade). The mail screens, the results and rankings
   screens and the account screens call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Lobby_StartOver(void) {
    LobbyConnect_Reset();
    clear_overlay_callback_pool();
    memset(gNetFront, 0, BY_GAME(0xB8B4, 0x79F4));
    gLobbyScreen[0] = 3;
    FrontEnd_ClearFade();
}
