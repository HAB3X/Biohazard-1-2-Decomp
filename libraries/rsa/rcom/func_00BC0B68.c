// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0B68.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library keeps a date and time
   in a time record of its own.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_001C48E8 memset
#define func_00BDC838 time_mi_loffset
#include "http/platform_time.h"

/* Works out the time some seconds and billionths of a second after a given time (or after time 0 when none is given),
   into the caller's time record. Out: the record, or 0 on failure.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0B68.c func_00BC0B68
HttpsTime *R_mtime_offset(HttpsTime *out, const HttpsTime *from, s64 seconds, s32 nanoseconds) {
    HttpsPlatformTime value;

    memset(&value, 0, sizeof(value));
    if (out) {
        if (from) {
            value.time = *from;
        }
        if (time_mi_loffset(&value, &value, nanoseconds, seconds) == 0) {
            *out = value.time;
            return out;
        }
    }
    return 0;
}
