// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > time_mi.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi.c). The machine-independent time of RCOM:
   time_mi_loffset and time_mi_cmp. The functions work on a 20-byte scratch: an 8-byte header and the 12-byte time
   (R_TimeMiPayload).
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/time_mi_2.h"

/* Compares two of the library's time records part by part. `result` gets 1, -1 or 0. The secure connection uses it when
   it checks a certificate's dates. Out: 0.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/time_mi.c time_mi_cmp
int time_mi_cmp(void *scratch1, void *scratch2, int *result) {
    int ret = 0;
    R_TimeMiPayload zero = {0};
    R_TimeMiPayload *p1, *p2;
    int cmpResult;

    p1 = (scratch1 == 0) ? &zero : &((R_TimeMiScratch *)scratch1)->time;
    p2 = (scratch2 == 0) ? &zero : &((R_TimeMiScratch *)scratch2)->time;

    if (p1->secHi > p2->secHi) {
        cmpResult = 1;
    } else if (p1->secHi < p2->secHi) {
        cmpResult = -1;
    } else if ((unsigned int)p1->secLo > (unsigned int)p2->secLo) {
        cmpResult = 1;
    } else if ((unsigned int)p1->secLo < (unsigned int)p2->secLo) {
        cmpResult = -1;
    } else if ((unsigned int)p1->nsec > (unsigned int)p2->nsec) {
        cmpResult = 1;
    } else if ((unsigned int)p1->nsec < (unsigned int)p2->nsec) {
        cmpResult = -1;
    } else {
        cmpResult = 0;
    }

    *result = cmpResult;
    return ret;
}
