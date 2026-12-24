// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0AE8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_mtime: the current time.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BDCAE8 time_mi_time
#include "http/platform_time.h"

/* Gives the present time in the library's own time record. Out: the record, or 0 on failure.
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
