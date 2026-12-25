// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0AE8.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library keeps a date and time
   in a time record of its own.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BDCAE8 time_mi_time
#include "http/platform_time.h"

/* Puts the present time into the caller's time record. Out: the record, or 0 when no record is given or the clock
   cannot be read.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0AE8.c func_00BC0AE8
HttpsTime *R_mtime(HttpsTime *out) {
    HttpsPlatformTime now;

    if (out) {
        if (time_mi_time(&now) == 0) {
            *out = now.time;
            return out;
        }
    }
    return 0;
}
