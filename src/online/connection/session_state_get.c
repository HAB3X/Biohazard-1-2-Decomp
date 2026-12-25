/* BOTH GAMES | online > connection > session_state_get.c */
/* Online play: how the game session (the link between the consoles playing together) is doing. One function. Part of
   the main program.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/packs.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "cngnet.h"

/* CngSessionStatGet: asks how the online game session is doing. A session is one online game: the link between
   the consoles playing together. In: p, the session's record. Out: its state, as CngNetMcsP2PPoll sets it: 0 idle
   (no game), 1 waiting for the network, 2 joining, 3 the game is running, 4 finished, 5 something has gone wrong.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003362E0
// src: MH1-SYM 0x0022E850
s32 CngSessionStatGet(CNGP2P *p) {
    return p->state;
}
