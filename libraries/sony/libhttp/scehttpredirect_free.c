// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpredirect_free.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "http/scehttp_2.h"

/* Frees each uri, then the array.
   Games: Both games (File 1's Japanese and US discs, and File 2).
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
