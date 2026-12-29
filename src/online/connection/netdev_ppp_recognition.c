/* BOTH GAMES | online > connection > netdev_ppp_recognition.c */
/* Network devices: moves the PPP recognition setting to the next one to try.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev04.c. */
#include "capcom/types_4.h"
#include "netdev_ppp_recognition_decls.h"

/* _reset_recognize: after a telephone modem log-in has failed, moves on to the next of four settings (AVE's lineMode),
   numbered 0 to 3 and tried in the order 1, 3, 2, 0 and round again. PppRecognize is the one the try started with.
   Out: 0 when there is another to try; -1 when the next is the one it started with, so all four have been tried.
   What each number picks is not known.
   Name: from Monster Hunter 1's decomp (mh1-xbox). */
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
