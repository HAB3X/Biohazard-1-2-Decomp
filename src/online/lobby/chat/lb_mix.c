/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > chat > lb_mix.c */
/* NETWK.BIN: closing the lobby's chat window.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_mix.c. The function keeps MH1's name, where it
 * belongs to the item mixing menu. */
#include "capcom/common_9.h"
#include "online_lobby_chat_decls.h"
#include "netwk_lobby_screens.h"



/* Lb_mix_init_member: lobby code from Monster Hunter, mix set up member.
   Closes the chat window and clears its lines.
   File 1 JP/US + File 2 only. */
// src: MH1 0x00535240
void Lb_mix_init_member(void) {
    D_0062E777[0] = 0;
    clear_chat_log();
}
