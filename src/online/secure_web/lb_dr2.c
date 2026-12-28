/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_dr2.c */
/* NETHTTP.BIN: two states of Capcom's web client (nethttp/cp_http.h), the part that fetches pages and data for the
   lobby: reading a web address before a transfer, and picking up the reply's body after it. One transfer runs as a
   chain of numbered states; the client calls the state's function every frame. CP_HTTP_END stops a transfer with an
   error code and the stage it stopped at, and moves it to state 0xB (the end state).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_dr2.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "nethttp/cp_http.h"
#include "collection_f2.h"
#include "sce.h"
#include "lb_dr2_decls.h"

/* netwk's EUC to Shift-JIS conversion, in place. likely: KanjiEuc2SjisEx (high; Monster Hunter's handler calls it at
   the same place) */
#define KanjiEuc2SjisEx euc_string_to_sjis_in_place

CpResponse *sceHTTPGetResponse(struct sceHTTPClient *client);
struct sceHTTPParsedURI *sceHTTPParseURI(const char *uri, int flags);
void KanjiEuc2SjisEx();

/* State 6 of a web transfer: copies the reply's body into the transfer's buffer (cut to fit, with an end marker), and
   turns Japanese text sent as EUC into Shift-JIS (the console's Japanese letter code) when the transfer asks and the
   page is not Shift-JIS already. Then moves on to state 7. Errors: 0x11 when the transfer was stopped, 7 when no reply
   came. Runs once a frame during a page fetch, after the request is sent (http_test_proc calls it from the state
   table).
   Name: from Monster Hunter 1's decomp (mh1-xbox); the "test" in the name is Monster Hunter's naming for these states,
   not a test.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005DA880
void http_test_06(CpHttp *http) {
    CpResponse *response;
    int body;
    int size;
    int length;

    /* Stopped by the caller, or no reply: end the transfer with that error. */
    if (http->abort != 0) {
        CP_HTTP_END(http, 0x11, 3, 0xB);
        return;
    }
    response = sceHTTPGetResponse(http->client);
    http->response = response;
    if (response == 0) {
        CP_HTTP_END(http, 7, 3, 0xB);
        return;
    }
    body = (int)http->response->body;
    /* A body: copy at most the buffer's size less 1 byte, and end it with 0. */
    if (body != 0) {
        size = http->response->length;
        length = http->buf_size;
        if (length <= size) {
            size = length - 1;
        }
        memcpy(http->buf, (void *)body, size);
        http->buf[size] = 0;
        http->len = size;
        /* Convert the letters when asked and the page is not Shift-JIS yet; the length is counted again. */
        if (http->convert != 0) {
#ifndef VERSION_F2_PAL    /* no Japanese pages */
            if (is_sjis(http, http->buf, size) == 0) {
                KanjiEuc2SjisEx(http->buf);
            }
#endif
            http->len = strlen((char *)http->buf);
        }
    } else {
        /* No body: an empty buffer. */
        *http->buf = 0;
        http->len = 0;
    }
    http->state = http->state + 1;
}

/* State 1 of a web transfer: reads (parses) the web address, and the proxy addresses (a go-between server) the flags
   ask for (flag value 1 the normal proxy, value 2 the secure one; both can be set), then moves on to state 2. A step
   of its own runs first and turns off the network's problem watch (CpInetInterfaceProblemEnable(0)). Errors: 0x11
   when the transfer was stopped, 1 when an address cannot be read. Runs once a frame at the start of a page fetch
   (http_test_proc calls it from the state table).
   Name: from Monster Hunter 1's decomp (mh1-xbox); "test" is Monster Hunter's naming for these states.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005D9B20
void http_test_01(CpHttp *http) {
    int flags;

    /* Step 0 once, then step 5 reads the addresses. */
    switch (http->step) {
    case 0:
        http->step = 5;
        CpInetInterfaceProblemEnable(0);
        return;
    case 5:
        if (http->abort != 0) {
            CP_HTTP_END(http, 0x11, 0, 0xB);
            return;
        }
        http->uri_70 = sceHTTPParseURI(http->url, 0x60);
        if (http->uri_70 == 0) {
            CP_HTTP_END(http, 1, 0, 0xB);
            return;
        }
        /* Code note: the flags are copied into a local first, as the original does, so the program comes out the
           same. */
        flags = http->flags;
        if (flags != 0) {
            if ((signed char)flags & 1) {
                http->uri_74 = sceHTTPParseURI(http->proxy_url, 0);
                if (http->uri_74 == 0) {
                    CP_HTTP_END(http, 1, 1, 0xB);
                    return;
                }
            }
            if (http->flags & 2) {
                http->uri_78 = sceHTTPParseURI(http->secure_proxy_url, 0);
                if (http->uri_78 == 0) {
                    CP_HTTP_END(http, 1, 1, 0xB);
                    return;
                }
            }
        }
        http->state = http->state + 1;
        http->step = 0;
    }
}
