// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c). */
#define http_crlf crlf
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

#include "nethttp/http/scehttp.h"

extern int sceHTTPLibIDV[6];

extern struct HttpMethod {
    int id;
    const char *name;
    int flag;
};

extern const char http_crlf[3];

extern int sceHTTPLibIDV[];

/* Appends data to the line in *pbuf up to the first "\r\n" or bare "\n",
   and stores in *consumed the bytes of data used. Returns 3 if the line is
   not complete, 1 for a non-empty line, 2 for an empty one, -1 if out of
   memory. cont: the previous block ended with '\r'. */
// src: OPENBN src/http/scehttp.c http_line_accum
int getline(char **pbuf, int len, const char *data, int datalen, int *consumed, int cont) {
    const char *p;
    const char *end;
    char *nb;
    int n;
    int start = len;

    if (*pbuf != 0 && cont != 0 && data[0] == http_crlf[1]) {
        *consumed = 1;
        len--;
        goto grow;
    }

    end = data + datalen;
    for (p = data; p < end; p++) {
        if (*p == http_crlf[0]) {
            if (p + 1 < end && p[1] == http_crlf[1]) {
                *consumed = p + 2 - data;
                goto grow;
            }
        } else if (*p == http_crlf[1]) {
            *consumed = p + 1 - data;
            goto grow;
        }
        len++;
    }

    if (*pbuf != 0)
        nb = xrealloc(*pbuf, len);
    else
        nb = xmalloc(len);
    if (nb == 0)
        return -1;
    memcpy(nb + start, data, len - start);
    *pbuf = nb;
    *consumed = datalen;
    return 3;

grow:
    if (*pbuf != 0)
        nb = xrealloc(*pbuf, len + 1);
    else
        nb = xmalloc(len + 1);
    if (nb == 0)
        return -1;
    if (start < len)
        memcpy(nb + start, data, len - start);
    nb[len] = 0;
    *pbuf = nb;
    return len == 0 ? 2 : 1;
}
