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

/* Returns 1 for the status codes without a body (204, 205, 304). */
// src: OPENBN src/http/scehttp.c http_status_has_no_body
int must_without_content(struct sceHTTPClient *conn) {
    switch (conn->response.status_code / 100) {
    case 2:
        switch (conn->response.status_code) {
        case 204:
        case 205:
            return 1;
        case 200:
        case 201:
        case 202:
        case 203:
        case 206:
            break;
        }
        break;
    case 3:
        switch (conn->response.status_code) {
        case 304:
            return 1;
        case 300:
        case 301:
        case 302:
        case 303:
        case 305:
        case 306:
        case 307:
            break;
        }
        break;
    case 1:
    case 4:
    case 5:
        break;
    }
    return 0;
}
