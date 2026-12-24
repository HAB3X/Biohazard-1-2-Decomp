/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > connection_lost_steps_f1.c */
/* Two small helpers for the lobby's "connection ended" steps. Part of NETWK.BIN, the program the disc loads for the
   online lobby.
   Games: File 1 JP/US only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* FrontEnd_SetMode3: sends the lobby's screens to their mode 3 (the "connection ended" steps) and starts that mode
   from its first step. In: o, the lobby screens' notes; byte 1 is the mode and bytes 0xE to 0x11 are its four step
   counters.
   Games: File 1 JP/US only.
   Versions: Japanese. */
void FrontEnd_SetMode3(u8 *o) {
    o[1] = 3;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* MemberRequest_GetResult: gives the result of the last "who is in this room" request to the server, as the server
   sent it.
   Games: File 1 JP/US only.
   Versions: Japanese. */
s8 MemberRequest_GetResult(void) {
    return gMemberRequestResult[0];
}
