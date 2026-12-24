// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpredirect.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */

#include "http/scehttp_2.h"

/* Enables redirection (up to count times) through option 3, or 4 if flag
   is set. */
/* Points a connection at a new address after the server answered "this page has moved". In: `uri`, the new address;
   `flag`, set when it is a proxy's address. Out: 0, or -1.
   Detail: Returns a NULL-terminated array with copies of the values of the "Location" headers (case-insensitive) of
   the response.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
/* Points a connection at a new address, for following a server's "this page has moved" answer. It also marks the
   connection so the next request asks for a fresh copy (see prepare_headers). In: `conn`; `uri`, the new address;
   `flag`, which of two address settings to change (3 when 0, 4 otherwise; likely: the page's address and the proxy's).
   Out: 0, or -1 on failure.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPSetRedirection
#line 59

int sceHTTPSetRedirection(struct sceHTTPClient *conn, struct sceHTTPParsedURI *uri, int flag) {
    int option_id;
    int result;

    if (conn == 0 || uri == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);  /* @bug: conn may be NULL here */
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
