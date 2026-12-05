// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c). */
/*
 * HTTP client library: connections, request building and sending, response
 * parsing (status line, headers, Keep-Alive, Content-Length and chunked
 * bodies), redirects, and the library tables and settings.
 */
/* Library ID string, never read. */

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "openbn/http/scehttp.h"

struct HttpMethod {
    int id;
    const char *name;
    int flag;
};

/* Returns 1 if the response is a redirect to follow. */
// src: OPENBN src/http/scehttp.c http_status_is_redirect
int check_state(struct sceHTTPClient *conn) {
    int ret = 0;

    switch (conn->response.status_code / 100) {
    case 3:
        switch (conn->response.status_code) {
        case 300:
        case 301:
        case 302:
        case 303:
        case 305:
        case 307:
            ret = 1;
            break;
        case 304:
            ret = 0;
            break;
        }
    case 1:  /* NOTE: bug: case 3 falls through, so this always returns 0 */
    case 2:
    case 4:
    case 5:
        ret = 0;
        break;
    }
    return ret;
}
