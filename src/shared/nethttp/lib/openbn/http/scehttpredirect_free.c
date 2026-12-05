// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). */
/*
 * HTTP redirection: the Location headers of a response and the redirection
 * option of a connection.
 */
/* Returns a NULL-terminated array with copies of the values of the
   "Location" headers (case-insensitive) of the response. */

#include "openbn/http/scehttp.h"

/* Frees each uri, then the array. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPFreeLocations
int sceHTTPFreeLocations(char **loc) {
    int i;

    for (i = 0; loc[i] != 0; i++)
        xfree(loc[i]);
    xfree(loc);
    return 0;
}
