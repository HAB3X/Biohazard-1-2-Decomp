/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_z09.c */
/* NETHTTP.BIN: state 16 of Capcom's HTTP client: goes on to state 17 with only the URLs left to free.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z09.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "nethttp/cp_http.h"

/* http_test_16: one step of fetching a web page for the lobby, the step taken when the fetch is given up early (the
   name is Monster Hunter's: an ordinary step, not a test). It notes that the error came at stage 1 (error_stage: how
   far the fetch had got; 1 is just after the start) and moves the fetch to step 0x11 (17), which only tidies up. In:
   http, the fetch's notes.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005DB990
void http_test_16(CpHttp *http) {
    http->error_stage = 1;
    http->state = 0x11;
}
