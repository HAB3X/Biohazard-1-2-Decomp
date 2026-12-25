// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDE870.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_get_ext_by_critical: the index of the next extension with this criticality after lastpos, or -1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE870.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Finds the next certificate extra that is, or is not, marked "must be understood". Out: its place, or -1.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link, but nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDE870.c func_00BDE870
int X509v3_get_ext_by_critical(STACK *sk, int crit, int lastpos) {
    int n;
    X509_EXTENSION *ex;
    if (sk == 0) {
        return -1;
    }
    lastpos++;
    if (lastpos < 0) {
        lastpos = 0;
    }
    n = sk->num;
    for (; lastpos < n; lastpos++) {
        ex = (X509_EXTENSION *)sk->data[lastpos];
        if ((ex->critical && crit) || ((!ex->critical) && (!crit))) {
            return lastpos;
        }
    }

    return -1;
}
