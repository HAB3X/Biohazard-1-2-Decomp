// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpredirect_free.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */

#include "http/scehttp_2.h"

/* Frees the list of addresses that sceHTTPParseLocations made: each text, then the list. Out: 0.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPFreeLocations
int sceHTTPFreeLocations(char **loc) {
    int i;

    for (i = 0; loc[i] != 0; i++) {
        xfree(loc[i]);
    }
    xfree(loc);
    return 0;
}
