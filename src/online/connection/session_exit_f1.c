// cc: mwcps2-3.0.1-020123 -O3 -str readonly
/* FILE 1 ONLY | online > connection > session_exit_f1.c */
/* File 1: ending the online session before it starts: the empty CngExitSession.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng03.c.
   Games: File 1 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cngnet.h"
#include "collection_f2.h"
#include "online_decls.h"
#include "online_connection_f1_decls.h"
#include "session_exit_f1_decls.h"

/* CngExitSession: does nothing (Cng: in-game network library). Leaving an online game's session needs no work here in
   File 1; the function is still called.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x0022E430
void CngExitSession() {
    /* empty */
}

/* CngExitSession_online: switches the game's online library off as play leaves online (Cng: in-game network library).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese. */
void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}

/* CngNetMcsP2PPoll: keeps an online game's link between the players' consoles going, once a frame.

   In: p, the link's notes. Each frame it works out how many seconds have passed since the session started and since
   the last frame (CngNetTimeGet), asks how the network is, and acts by the link's state:
     1  waiting for the network: move to state 2 once it is ready
     2  joining: when InetConnectStart answers 3 (all players connected), note how many there are, which one this
        console is, the order of play, and whether this console is the host (player 0); start the session and move to
        state 3. An answer of 4 (joining failed) moves to state 5. But InetConnectStart always answers 1 in this game
        (connection_setup.c), so a link in state 2 never moves on here: the session is not started through this step
     3  running: do one frame of the session (mcsls_move); if it reports an error, move to state 5
     4, 5  finished: nothing more to do
   If the network itself reports an error (status 4), the link goes to state 5.
   Runs every frame of online play, from the packet queue's poll (CngNetAQPoll).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: File 1 only.
   Versions: Japanese. File 2's copy (p2p_poll_f2.c) also records a serious session error when the network reports an
   error. */
// src: MH1 0x0022E450
void CngNetMcsP2PPoll(CNGP2P *p) {
    f32 t;
    s32 i;
    s32 r;

    t = CngNetTimeGet();
    t -= p->start;
    p->delta = t - p->elapsed;
    p->elapsed = t;
    r = CnInetNetworkStatusCheck();
    /* 2: the network is up. */
    if (r == 2) {
        switch (p->state) {
        case 1:
            p->state = 2;
            break;
        case 2:
            r = InetConnectStart();
            /* 3: every player is connected; 4: joining failed. */
            if (r == 3) {
                p->num = InetGame[0];
                p->me = gNetSelfIndex[0];
                for (i = 0; i < InetGame[0]; i++) {
                    p->order[i] = i;
                }
                p->isHost = gNetSelfIndex[0] == 0 ? 1 : 0;
                p->start = CngNetTimeGet();
                p->elapsed = 0.0f;
                mcsls_init(gConnSocket[0], gNetSelfIndex[0], InetGame[0]);
                mcsls_run_game_move();
                p->state = 3;
            } else if (r == 4) {
                p->state = 5;
            }
            break;
        case 3:
            if (mcsls_move() != 0) {
                p->state = 5;
            }
            break;
        case 4:
        case 5:
            break;
        }
    } else {
        switch (r) {
        case 4:
            p->state = 5;
            break;
        }
    }
}
