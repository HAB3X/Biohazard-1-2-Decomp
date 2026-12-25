/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_z08.c */
/* NETHTTP.BIN: state 2 of Capcom's HTTP client: makes the libhttp client.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z08.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "nethttp/cp_http.h"

struct sceHTTPClient *sceHTTPCreate(void);

/* http_test_02: step 2 of fetching a web page for the lobby: makes the "client", the object Sony's web library does
   a fetch with. The name is Monster Hunter's: an ordinary step, not a test. In: http, the fetch's notes. If the fetch
   was called off, it ends at once with error 17 (0x11, "called off"); if the client cannot be made, it ends with
   error 2. Either way CP_HTTP_END notes the error, that it came at stage 1, and sends the fetch to step 11 (0xB),
   where a failed fetch ends. Otherwise the fetch goes on to step 3.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005D9C70
void http_test_02(CpHttp *http) {
    struct sceHTTPClient *client;

    /* Called off: error 17, stage 1, on to step 11. */
    if (http->abort != 0) {
        CP_HTTP_END(http, 0x11, 1, 0xB);
        return;
    }
    client = sceHTTPCreate();
    http->client = client;
    /* No client: error 2, stage 1, on to step 11. Else on to the next step, from its start. */
    if (client == 0) {
        CP_HTTP_END(http, 2, 1, 0xB);
        return;
    }
    http->state = http->state + 1;
    http->step = 0;
}
