/* FILE 1 JP/US ONLY | online > lobby > talking to the server > lb_cli_f1.c */
/* NETWK.BIN: File 1's own callback that keeps the status of a room the server has told about.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
 * LICENSES/borrowed-mh1.txt): src/lobby/f/lb_cli.c. */
#include "capcom/g_alias.h"
#include "capcom/lbsys_g.h"
#include "capcom/lobby_b.h"
#include "lb_cli_f1_decls.h"

/* Stores the status byte of the room the server has just told about (cnLBS_Get_RoomStatus) in that room's PlazaInfo
   entry.
   File 1 JP/US only. */
// src: MH1-SYM 0x005C1530
void CallBack_Event_RoomStatus(void) {
    u16 plazaNumber;

    cnetGet_Room_LastRecvNumber(&plazaNumber);
    cnLBS_Get_RoomStatus(plazaNumber, (u8 *)&PlazaInfo + ((plazaNumber - 1) * 0x15C) + 0xE);
}
