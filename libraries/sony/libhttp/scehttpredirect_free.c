// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpredirect_free.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"

/* Frees the list of addresses that sceHTTPParseLocations made: each text, then the list. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPFreeLocations
int sceHTTPFreeLocations(char **loc) {
    int i;

    for (i = 0; loc[i] != 0; i++) {
        xfree(loc[i]);
    }
    xfree(loc);
    return 0;
}
