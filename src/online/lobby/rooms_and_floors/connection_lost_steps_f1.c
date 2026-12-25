/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > connection_lost_steps_f1.c */
/* Two small helpers for the lobby's "connection ended" steps. Part of NETWK.BIN, the program the disc loads for the
   online lobby.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* FrontEnd_SetMode3: switches the lobby's screens to their mode 3 and starts it at its first step. The pop-up menu's
   item 4 calls it (run_chosen_popup_item); in File 2 that item opens the mailbox (Mailbox_Open), so mode 3 is most
   likely File 1's mailbox. The player sees that mode's screen open. In: o, the lobby screens' notes: o[1] is which
   mode is on screen, and bytes 14 to 17 of o are the four step counters the mode keeps (one for each level of its
   steps).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void FrontEnd_SetMode3(u8 *o) {
    o[1] = 3;       /* the mode */
    o[0xE] = 0;     /* its four step counters, back to the start */
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* MemberRequest_GetResult: gives the result of the last "who is in this room" request to the server, as the server
   sent it. File 1's room screen step func_005A9A20 asks for it after sending the request.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s8 MemberRequest_GetResult(void) {
    return gMemberRequestResult[0];
}
