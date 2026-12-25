// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_cleanup_response.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c). HTTP client library: connections, request building and
   sending, response parsing (status line, headers, Keep-Alive, Content-Length and chunked bodies), redirects, and the
   library tables and settings.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"

/* Empties the reply record of a web connection: frees the headers, the status words and the body, and zeroes the
   counts. In: `conn`. Out: 0. transaction (http_client.c) calls it before each new reply, and sceHTTPCleanUpResponse
   when the game is done with a reply.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_cleanup_response_impl
int cleanup_response(struct sceHTTPClient *conn) {
    conn->response.status_code = 0;
    conn->response.https = 0;
    sceHTTPFreeHeaderList(conn->response.headers);
    conn->response.headers = 0;
    if (conn->response.reason != 0) {
        xfree(conn->response.reason);
        conn->response.reason = 0;
    }
    if (conn->response.body != 0) {
        xfree(conn->response.body);
        conn->response.body = 0;
    }
    conn->response.length = 0;
    conn->response.timed_out = 0;
    conn->response.date = 0;
    return 0;
}
