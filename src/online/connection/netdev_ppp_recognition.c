/* BOTH GAMES | online > connection > netdev_ppp_recognition.c */
/* Network devices: moves the PPP recognition setting to the next one to try.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev04.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "netdev_ppp_recognition_decls.h"

/* _reset_recognize: after a telephone modem log-in has failed, moves on to the next way of proving who the player is
   to the internet provider. There are four ways, numbered 0 to 3, tried in the order 1, 3, 2, 0 and round again.
   PppRecognize is the way the try started with. Out: 0 when there is another way to try; -1 when the next way is the
   one it started with, so all four have been tried. Which way each number is has not been read yet.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00238070
int _reset_recognize(void) {
    switch (Ppp_connection_param[0]) {
    case 1:
        Ppp_connection_param[0] = 3;
        break;
    case 3:
        Ppp_connection_param[0] = 2;
        break;
    case 2:
        Ppp_connection_param[0] = 0;
        break;
    case 0:
        Ppp_connection_param[0] = 1;
        break;
    }
    return -(PppRecognize == Ppp_connection_param[0]);
}
