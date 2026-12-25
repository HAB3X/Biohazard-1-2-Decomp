/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > chat > lb_mix.c */
/* NETWK.BIN: closing the lobby's chat window.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_mix.c. The function keeps MH1's name, where it
 * belongs to the item mixing menu.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "online_lobby_chat_decls.h"
#include "netwk_lobby_screens.h"



/* Lb_mix_init_member: closes the lobby's chat window and empties its lines (Lb: lobby code from Monster Hunter). The
   name is Monster Hunter's, where the same code belongs to the item mixing menu. Runs whenever the lobby resets a
   screen: entering or leaving a room or lobby, the room list (init_dir3_room_frontend) and the hand-over screens.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x00535240
void Lb_mix_init_member(void) {
    gChatFocus[0] = 0;
    clear_chat_log();
}
