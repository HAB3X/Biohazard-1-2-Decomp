/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_z09.c */
/* NETHTTP.BIN: state 16 of Capcom's HTTP client: goes on to state 17 with only the URLs left to free.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z09.c. */
#include "nethttp/cp_http.h"

/* Records an error at stage 1 and sets the HTTP task to state 0x11.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005DB990
void http_test_16(CpHttp *http) {
    http->error_stage = 1;
    http->state = 0x11;
}
