// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_http_line_accum.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c).
   getline: accumulates a header or chunk-size line across network blocks, ending at CR LF or a bare LF.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "nethttp/http/scehttp.h"

extern const char crlf[3];

/* Takes one line out of received data and adds it to the line being built. A line ends at the two end-of-line
   characters together (carriage return then line feed, crlf), or at a line feed alone. In: `pbuf`, the line so far
   (0 to start one); `len`, its length; `data`, `datalen`, the received data; `consumed`, where to put how much data
   was used; `cont` ("continued"), set when the last data ended on a carriage return.
   Out: 1 for a complete line; 2 for a complete, empty line; 3 when the data ran out before the line's end (call again
   with more); -1 when memory ran out. read_response, process_header and hashed_recv (scehttp.c) call it for each
   line of a server's reply.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_line_accum
int getline(char **pbuf, int len, const char *data, int datalen, int *consumed, int cont) {
    const char *p;
    const char *end;
    char *nb;
    int n;
    int start = len;

    /* The line's end was split across two receives: this data starts with the line feed. The carriage return was
       already added to the line, so the length drops by one to take it off again. */
    if (*pbuf != 0 && cont != 0 && data[0] == crlf[1]) {
        *consumed = 1;
        len--;
        goto grow;
    }

    /* Look for the line's end in the data. */
    end = data + datalen;
    for (p = data; p < end; p++) {
        if (*p == crlf[0]) {
            if (p + 1 < end && p[1] == crlf[1]) {
                *consumed = p + 2 - data;
                goto grow;
            }
        } else if (*p == crlf[1]) {
            *consumed = p + 1 - data;
            goto grow;
        }
        len++;
    }

    /* Not found: add all the data to the line and ask for more. */
    if (*pbuf != 0) {
        nb = xrealloc(*pbuf, len);
    } else {
        nb = xmalloc(len);
    }
    if (nb == 0) {
        return -1;
    }
    memcpy(nb + start, data, len - start);
    *pbuf = nb;
    *consumed = datalen;
    return 3;

/* Found: add the data up to the line's end, and finish the line with a 0. */
grow:
    if (*pbuf != 0) {
        nb = xrealloc(*pbuf, len + 1);
    } else {
        nb = xmalloc(len + 1);
    }
    if (nb == 0) {
        return -1;
    }
    if (start < len) {
        memcpy(nb + start, data, len - start);
    }
    nb[len] = 0;
    *pbuf = nb;
    return len == 0 ? 2 : 1;
}
