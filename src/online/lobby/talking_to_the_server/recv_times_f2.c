/* FILE 2 ONLY | online > lobby > talking to the server > recv_times_f2.c */
/* Two time limits the lobby server sends. Part of NETWK.BIN, the program the disc loads for the online lobby.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_talking_to_the_server_f2_decls.h"

u8 *GetRecvData32(u32 *, u8 *);

/* File 2's reader for the answer to command 0x61A1: two time limits the lobby server sends, during the login.
   The limits say how long the game puts up with a stalled connection before it ends the online game. The server sends
   each in sixtieths of a second. The first is kept in frames of the game (gStallLimitFrames: seconds times 30); the
   second in seconds (gStallLimitSeconds). A limit of 0 leaves the old value. Nothing is read unless the login job runs
   (D_0064C4E8, burst job 0's running mark, as File 1's twins test it) and the answer has no error (D_0064C69C, the
   received message's error). Runs when that answer arrives (the lobby's table of message readers calls it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void _cnet_RecvFromLbs_AnswerTimeLimits(void) {
    u32 first = 0;
    u32 second = 0;

    if (D_0064C4E8[0] != 0 && D_0064C69C[0] == 0) {
        GetRecvData32(&second, GetRecvData32(&first, recv_work));
        if (first != 0) {
            gStallLimitFrames = first / 60 * 30;
        }
        if (second != 0) {
            gStallLimitSeconds = second / 60;
        }
    }
}
