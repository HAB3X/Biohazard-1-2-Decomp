// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0CC8.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library keeps a date and time
   in a time record of its own.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BDBF58 time_mi_import
#include "http/platform_time.h"

/* Reads a time from data in a given format (such as a certificate's date text) into the caller's time record. Out: 0;
   the reader's error number; or 10017 (0x2721) when no record is given.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0CC8.c func_00BC0CC8
s32 R_mtime_import(const void *data, s32 length, s32 format, HttpsTime *out) {
    HttpsPlatformTime value;
    s32 status;

    if (!out) {
        return 0x2721;
    }
    status = time_mi_import(&value, format, data, length);
    *out = value.time;
    return status;
}
