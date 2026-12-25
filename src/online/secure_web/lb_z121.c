/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_z121.c */
/* NETHTTP.BIN: gives a transfer slot of Capcom's HTTP client back.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z121.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "nethttp/cp_http.h"
#include "collection_f2.h"


/* HttpTaskPush: gives back the notes of one finished web-page fetch, so they can be used for the next: "push" puts
   them back on the pile of free notes (the name is Monster Hunter's). If the notes are in use, they are wiped. In:
   http, the fetch's notes. Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005D9710
int HttpTaskPush(CpHttp *http) {
    if (http->used != 0) {
        memset(http, 0, sizeof(CpHttp));
    }
    return 0;
}
