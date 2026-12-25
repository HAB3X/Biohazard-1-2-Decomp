/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_z10.c */
/* NETHTTP.BIN: states 19 and 20 of Capcom's HTTP client: step on, and mark the transfer finished.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z10.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "nethttp/cp_http.h"

/* http_test_19: step 19 of fetching a web page for the lobby: nothing to do but go on to the next step. It keeps
   the numbering of Monster Hunter's steps, whose name it has (an ordinary step, not a test). In: http,
   the fetch's notes.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005DBA60
void http_test_19(CpHttp *http) {
    http->state = http->state + 1;
}

/* http_test_20: step 20, the last: marks the fetch as finished (its "in use" value goes to 2: done), so the page can be
   shown.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005DBA70
void http_test_20(CpHttp *http) {
    http->used = 2;
}
