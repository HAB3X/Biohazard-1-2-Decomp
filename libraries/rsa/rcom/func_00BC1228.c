// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC1228.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library keeps a date and time
   in a time record of its own.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1228.c.
   The words these comments use are explained in libraries/README.md. */

#include "http/time_callbacks.h"
#include "rcom/r_com.h"

/* Makes a 12-byte time record holding the present time. Out: the record, or nothing when memory runs out or the clock
   cannot be read (the memory is then given back).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BC1228.c func_00BC1228
void *R_time_new(void) {
    HttpsTime *time;
    void *filled;

    time = (HttpsTime *)R_malloc(sizeof(HttpsTime));
    filled = 0;
    if (time != 0) {
        filled = R_time(time);
        if (filled == 0) {
            R_free(time);
        }
    }
    return filled;
}
