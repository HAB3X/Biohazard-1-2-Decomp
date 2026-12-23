/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lb_bz23.c */
/* NETWK.BIN: the lobby servers already tried, and the restart of the lobby's screens.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_bz23.c. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "lb_bz23_decls.h"


/* Notes the server of this connection as tried, so it is not chosen again; at most 10 are kept.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005B5D70
void cnLbc_Set_NgServerId(void) {
    if (D_0023C1E0 < 0xA) {
        memcpy(D_008B8F00[D_0023C1E0], D_008B8EE0, 0x14);
        D_0023C1E0++;
    }
}

/* Starts the lobby over: clears the lobby's work and goes to lobby screen 3, the screen that connects to the lobby
   server again (LobbyServer_ConnectStep in File 1, Menu_State3Step in File 2). The mail screens, the results and
   rankings screens and AccountScreens_RunMenu call it.
   File 1 JP/US + File 2 only. */
void Lobby_StartOver(void) {
    LobbyConnect_Reset();
    clear_overlay_callback_pool();
    memset(gNetFront, 0, BY_GAME(0xB8B4, 0x79F4));
    gLobbyScreen[0] = 3;
    FrontEnd_ClearFade();
}
