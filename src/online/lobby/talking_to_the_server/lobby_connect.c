/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lobby_connect.c */
/* NETWK.BIN: opening the connection to the lobby server: connect_ps2 opens the socket; the caller then sends the
 * login.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_connect.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/lobby_globals.h"
#include "capcom/common_9.h"
#include "lobby_connect_decls.h"

void LobbyRecv_Reset(void);

/* connect_ps2: opens the connection to the lobby server. In: addr and port, the server's internet address and door
   number (the number that picks the program on that computer); openArg, a setting passed on to the console's network
   library (CpInetTcpOpen). Out: the new connection's number (see the bug). It also gets ready to receive the server's
   first message. Runs when the game connects to the lobby server (LobbyServer_Connect, LobbyConnect_StepOpenSocket).
   Name: from Monster Hunter 1's symbols.

   @bug: the function ends without giving an answer. The callers still get the connection's number, only because the
   last network call happens to leave it where an answer would be and LobbyRecv_Reset does not disturb it. On the
   PlayStation 2 this works every time, so the player sees nothing; a version for another machine must give
   CpInetTcpOpen's answer back properly.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005B53F0 (Monster Hunter 2 has the same code at 0x007AF690)
s32 connect_ps2(u32 addr, u16 port, s32 openArg) {
    NetAddr dest;

    dest.addr = addr;
    dest.port = port;
    dest.openArg = openArg;
    CpInetTcpOpen(&dest);
    LobbyRecv_Reset();
}

/* LobbyRecv_Reset: gets ready to receive a new message from the lobby server. A message arrives in pieces, front
   part ("header") first; this forgets any half-received message, so the next bytes are taken as a header. Runs for
   each new connection (connect_ps2) and when a message is received (receive_lobby_packet).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007AF660
void LobbyRecv_Reset(void) {
    gLobbyRecvGot = 0;
    gLobbyRecvSize = 0;
    gLobbyRecvPart = 1;
    gLobbyRecvHdrDone = 0;
}
