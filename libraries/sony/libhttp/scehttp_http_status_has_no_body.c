// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_http_status_has_no_body.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c).
   must_without_content: whether a response status carries no body.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"

/* Says whether the reply's status number is one that never has a body: 204 and 205 (done, nothing to show) and 304
   (not changed). In: `conn`. Out: 1 for those, 0 otherwise.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
