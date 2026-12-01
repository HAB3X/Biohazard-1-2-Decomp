// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE870.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDE870 X509v3_get_ext_by_critical

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BDE870.c func_00BDE870
int func_00BDE870(STACK *sk, int crit, int lastpos) {
    int n;
    X509_EXTENSION *ex;
    if (sk == 0)
        return -1;
    lastpos++;
    if (lastpos < 0)
        lastpos = 0;
    n = sk->num;
    for (; lastpos < n; lastpos++) {
        ex = (X509_EXTENSION *)sk->data[lastpos];
        if ((ex->critical && crit) || ((!ex->critical) && (!crit)))
            return lastpos;
    }

    return -1;
}
