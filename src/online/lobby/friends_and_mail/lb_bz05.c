/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > friends and mail > lb_bz05.c */
/* NETWK.BIN: the friend list as loaded from the save data.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_bz05.c, Capcom's file name there.
   MH1's name CNFile stands for the address name until its users in other parts take the name. */
#include "capcom/lobby_f.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "lb_bz05_decls.h"


/* Copies the friend list from the save data into the lobby's list and into a second copy to edit.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005B25B0
void cpn_GetCNData(void) {
    memcpy(Friend_data, CNFile, 2400);
    memcpy(tmp_friend_data, CNFile, 2400);
}
