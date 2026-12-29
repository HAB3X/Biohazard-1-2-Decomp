/* FILE 1 JP/US ONLY | online > lobby > talking to the server > lb_cli_f1.c */
/* NETWK.BIN: File 1's own callback that keeps the status of a room the server has told about.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
 * LICENSES/borrowed-mh1.txt): src/lobby/f/lb_cli.c. */
#include "capcom/g_alias.h"
#include "capcom/lbsys_g.h"
#include "lb_cli_f1_decls.h"

/* CallBack_Event_RoomStatus: keeps a lobby room's status when the server reports it (open, full, playing...). The
   network code calls it when such a report arrives. It asks which room the report was about (its number, counted
   from 1) and stores the
   status in that room's row of the room table (gRoomRecords: one row of 348 bytes, 0x15C, for each room; the status is
   byte 14, 0xE, of the row).
   Name: from Monster Hunter 1's symbols. */
// src: MH1-SYM 0x005C1530
void CallBack_Event_RoomStatus(void) {
    u16 roomNumber;

    cnetGet_Room_LastRecvNumber(&roomNumber);
    cnLBS_Get_RoomStatus(roomNumber, (u8 *)&gRoomRecords + ((roomNumber - 1) * 0x15C) + 0xE);
}
