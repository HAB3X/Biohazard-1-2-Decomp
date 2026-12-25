// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_time_scan.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_time.c).
   R_time_from_int: sets a time object from a number of seconds.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_com.h"

/* Sets a time record from a count of seconds since 1970. Nothing in the tree calls it. Out: 0, or an error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_from_int
int R_time_from_int(void *timeObj, int value) {
    unsigned long buf;
    unsigned char *p;

    p = (unsigned char *)&value;
    buf = ((unsigned long)(*(p++))) << 24;
    buf |= ((unsigned long)(*(p++))) << 16;
    buf |= ((unsigned long)(*(p++))) << 8;
    buf |= ((unsigned long)(*(p++)));
    return R_time_import(&buf, 4, R_TIME_FMT_SECONDS, timeObj);
}
