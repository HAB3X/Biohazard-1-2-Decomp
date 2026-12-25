// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_http_status_is_redirect.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c).
   check_state: meant to say whether a response is a redirect to follow.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"

/* Is meant to say whether the reply is a redirect (the server saying "the page is at another address") to follow:
   status 300, 301, 302, 303, 305 or 307. Because of the bug noted inside, it always answers 0, so the library never
   follows a redirect by itself. In: `conn`. Out: 0. transaction (http_client.c) calls it after each reply. Sony's
   name says only "check the state".
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
    /* @bug (a mistake in Sony's code, kept because the game has it): the 3xx part has no "break", so it runs on into
       the lines below, which set the answer back to 0. */
    case 1:
    case 2:
    case 4:
    case 5:
        ret = 0;
        break;
    }
    return ret;
}
