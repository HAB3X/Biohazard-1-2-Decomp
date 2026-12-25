// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0D28.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library keeps a date and time
   in a time record of its own.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BDB780 time_mi_export
#include "http/platform_time.h"

/* Writes a time record out as data in a given format. Out: 0; the writer's error number; or 10017 (0x2721) when no time
   is given.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0D28.c func_00BC0D28
s32 R_mtime_export(const HttpsTime *time, s32 format, void *data, s32 length) {
    HttpsPlatformTime value;
    s32 written;

    if (!time) {
        return 0x2721;
    }
    value.time = *time;
    return time_mi_export(&value, format, data, &written, length);
}
