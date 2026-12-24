// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0C18.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_mtime_cmp: compares two times; a null time counts as zero.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_001C48E8 memset
#define func_00BDB6B8 time_mi_cmp
#include "http/platform_time.h"

/* Compares two times. Out: negative, 0 or positive as the first is earlier, the same or later.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0C18.c func_00BC0C18
s32 R_mtime_cmp(const HttpsTime *first, const HttpsTime *second) {
    HttpsPlatformTime a, b;
    s32 comparison;

    memset(&a, 0, sizeof(a));
    memset(&b, 0, sizeof(b));
    if (first) {
        a.time = *first;
    }
    if (second) {
        b.time = *second;
    }
    time_mi_cmp(&a, &b, &comparison);
    return comparison;
}
