// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpredirect.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"

/* Points a connection at a new address, for following a server's "this page has moved" answer. It also marks the
   connection so the next request asks for a fresh copy (see prepare_headers). In: `conn`; `uri`, the new address;
   `flag`, which address to change: 0 the page's own (sceHTTPSetOption's setting 3, SCE_HTTP_OPT_URI), anything else
   the proxy's (setting 4, SCE_HTTP_OPT_PROXY; a proxy is a go-between server). Out: 0, or -1 on failure. Nothing in
   the game's C calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPSetRedirection
#line 59

int sceHTTPSetRedirection(struct sceHTTPClient *conn, struct sceHTTPParsedURI *uri, int flag) {
    int option_id;
    int result;

    if (conn == 0 || uri == 0) {
        /* @bug (a mistake in Sony's code, kept because the game has it): when conn is 0 (no connection), this still
           writes the error into it, which writes to memory address 0. */
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    option_id = flag ? 4 : 3;
    result = sceHTTPSetOption(conn, option_id, uri);
    if (result < 0) {
        return -1;
    }
    conn->redirect_flag = 1;
    return 0;
}
