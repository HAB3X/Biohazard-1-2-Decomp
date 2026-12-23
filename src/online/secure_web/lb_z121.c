/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_z121.c */
/* NETHTTP.BIN: gives a transfer slot of Capcom's HTTP client back.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z121.c. */
#include "nethttp/cp_http.h"
#include "collection_f2.h"


/* Clears the HTTP task record if it is in use and returns 0.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005D9710
int HttpTaskPush(CpHttp *http) {
    if (http->used != 0) {
        memset(http, 0, sizeof(CpHttp));
    }
    return 0;
}
