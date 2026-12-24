// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpredirect_parse.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "http/scehttp_2.h"

extern char D_0071A970[];

/* Collects the new addresses a server gave in "Location" headers when it answered "this page has moved". Out: a list
   of the addresses ending in 0, or 0 when there are none.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPParseLocations
char **sceHTTPParseLocations(struct sceHTTPResponse *resp) {
    struct sceHTTPHeaderList *node;
    int count;
    char **arr;

    if (resp == 0) {
        goto err;
    }
    count = 0;
    for (node = resp->headers; node != 0; node = node->next) {
        if (sceHTTPLibStrcasecmp(node->name, D_0071A970 /* "Location" */) == 0) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    arr = xmalloc((count + 1) * 4);
    if (arr == 0) {
    err:
        return 0;
    }
    arr[count] = 0;
    count = 0;
    for (node = resp->headers; node != 0; node = node->next) {
        if (sceHTTPLibStrcasecmp(node->name, D_0071A970 /* "Location" */) == 0) {
            arr[count] = sceHTTPLibStrsave(node->value);
            count++;
        }
    }
    return arr;
}
