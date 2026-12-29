/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > friends and mail > lb_bz05.c */
/* The friend list as loaded from the save data. Part of NETWK.BIN, the program for the online lobby.
    Versions: Japanese (File 1's European disc has no online play).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_bz05.c, Capcom's file name there.
   MH1's name CNFile stands for the address name until its users in other parts take the name. */
#include "netwk_ver.h"
#include "capcom/lobby_f.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "lb_bz05_decls.h"


/* cpn_GetCNData: fetches your friend list when you enter the online lobby. The list is kept in your save data
   (CNFile, 2,400 bytes). This makes two copies of it: Friend_data, the list the lobby shows, and tmp_friend_data, a
   second copy for the lobby to change.
   The name is Capcom's own, from Monster Hunter's symbols; what "cpn" and "CN" stand for is not known.
   Runs when File 2's front end is set up and when the front end resets (FrontEnd_Setup, FrontEnd_Reset).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese. File 1's European disc has no online play. */
// src: MH1 0x005B25B0
void cpn_GetCNData(void) {
    memcpy(Friend_data, CNFile, F1_US(F2_WEST(2400, 2800), 2800));
    memcpy(tmp_friend_data, CNFile, F1_US(F2_WEST(2400, 2800), 2800));
}
