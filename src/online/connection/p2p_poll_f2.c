// cc: mwcps2-3.0.1-020123 -O3 -str readonly
/* FILE 2 ONLY | online > connection > p2p_poll_f2.c */
/* File 2's copy of the peer-to-peer session's frame update. It is built with the compiler of File 1's copy
   (session_exit_f1.c), not File 2's usual one, so it has a file of its own.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cngnet.h"
#include "online_decls.h"
#include "online_connection_f1_decls.h"
#include "session_exit_f1_decls.h"

/* CngNetMcsP2PPoll: keeps an online game's link between the players' consoles going, once a frame.

   In: p, the link's notes. Each frame it works out how much time has passed, asks how the network is, and acts by
   the link's state:
     1  waiting for the network: move to state 2 once it is ready
     2  joining: when all players are connected, note how many there are, which one this console is, the order of
        play, and whether this console is the host (player 0); start the session and move to state 3. When joining
        fails (answer 4), move to state 5
     3  running: do one frame of the session; if it reports an error, move to state 5
     4, 5  finished: nothing more to do
   If the network itself reports an error (status 4), the link goes to state 5 and a serious session error (5) is
   recorded.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: File 2 only.
   Versions: Japanese. File 1's copy (session_exit_f1.c) does not record the serious session error. */
// src: File 1's CngNetMcsP2PPoll (MH1 0x0022E450)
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
            /* 4: the network reports an error. */
            p->state = 5;
            mcsls_critical_error(5);
            break;
        }
    }
}
