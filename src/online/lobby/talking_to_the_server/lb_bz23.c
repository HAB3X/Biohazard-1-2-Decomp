/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lb_bz23.c */
/* NETWK.BIN: the lobby servers already tried, and the restart of the lobby's screens.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_bz23.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "lb_bz23_decls.h"


/* cnLbc_Set_NgServerId: notes that the lobby server just tried did not work, so it is not picked again. ("Ng" is "no
   good".) The server's 20-byte id (D_008B8EE0) is added to the list of bad servers (D_008B8F00; D_0023C1E0 counts
   them). The list holds 10; later ones are not kept.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005B5D70
void cnLbc_Set_NgServerId(void) {
    if (D_0023C1E0 < 0xA) {
        memcpy(D_008B8F00[D_0023C1E0], D_008B8EE0, 0x14);
        D_0023C1E0++;
    }
}

/* Lobby_StartOver: takes the player back to the start of the online lobby after the link to the lobby server is lost
   or dropped on purpose. It resets the connection, stops the lobby's per-frame jobs, wipes the lobby screens' notes
   (0xB8B4 bytes in File 1, 0x79F4 in File 2), and goes to lobby screen 3, the screen that connects to the lobby
   server again. The mail screens, the results and rankings screens and the account screens call it.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void Lobby_StartOver(void) {
    LobbyConnect_Reset();
    clear_overlay_callback_pool();
    memset(gNetFront, 0, BY_GAME(0xB8B4, 0x79F4));
    gLobbyScreen[0] = 3;
    FrontEnd_ClearFade();
}
