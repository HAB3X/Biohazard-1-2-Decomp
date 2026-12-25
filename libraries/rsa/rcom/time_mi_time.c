// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > time_mi_time.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi_time.c).
   time_mi_time: the current time from the console's clock, in whole seconds.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <sys/time.h>
#include "nethttp/rcom-1.1.0/time_mi.h"

long sceGetTime(void);

/* Fills a time record with the present time from the console's clock, in whole seconds (the part below a second is set
   to 0). Out: 0; an error when no record is given or the clock gives no time.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/time_mi_time.c time_mi_time
int time_mi_time(void *scratch) {
    long now;
    int ret;
    R_TimeMiScratch *p;

    ret = 0;
    p = scratch;

    if (scratch == 0) {
        ret = R_ERROR_NULL_ARG;
    } else {
        now = sceGetTime();
        if (now == -1) {
            ret = R_ERROR_BAD_VALUE;
        } else {
            p->time.nsec = 0;
            p->time.secLo = (int)now;
            p->time.secHi = 0;
        }
    }
    return ret;
}
