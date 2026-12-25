// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00B9EC90.c */
/* netdnas: checks that an ASN.1 UTCTime string (YYMMDDhhmm[ss] followed by Z or a +hhmm/-hhmm offset) is well formed,
   field by field against the limit tables in the overlay's data. RCOM 1.1.0, the crypto library under the overlay's
   SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EC90.c.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00754A50 f2_D_00740850
#define D_00754A30 f2_D_00740830
#endif

#include "http/ssleay_091b_types.h"

/* The lowest (D_00754A30) and highest (D_00754A50) value of each field: year, month, day, hour, minute, second,
   offset hours, offset minutes. The data holds {0, 1, 1, 0, 0, 0, 0, 0} and {99, 12, 31, 23, 59, 59, 12, 59}. */
extern int D_00754A30[8];
extern int D_00754A50[8];

/* Checks that a text holds a well-formed short date and time (two-digit year, month 1 to 12, day 1 to 31 and so on,
   then "Z" or a time-zone offset), as certificates carry. Out: 1 when it does, 0 when not. SSL-C's ASN1_UTCTIME_check:
   the disc check's list of names it shares with the secure web program (netdnas.lib.txt) gives ASN1_UTCTIME_check this
   address. That list already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9EC90.c func_00B9EC90
int func_006CF628(ASN1_STRING *d) {
    /* min is initialized to {0, 1, 1, 0, 0, 0, 0, 0}. */
    extern int D_00754A30[8];
    /* max is initialized to {99, 12, 31, 23, 59, 59, 12, 59}. */
    extern int D_00754A50[8];
    char *a;
    int n;
    int i;
    int l;
    int o;
    if (d->type != 23) {
        return 0;
    }
    l = d->length;
    a = (char *)d->data;
    o = 0;
    if (l < 11) {
        goto err;
    }
    for (i = 0; i < 6; i++) {
        if ((i == 5) && (((a[o] == 'Z') || (a[o] == '+')) || (a[o] == '-'))) {
            i++;
            break;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = a[o] - '0';
        if ((++o) > l) {
            goto err;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = ((n * 10) + a[o]) - '0';
        if ((++o) > l) {
            goto err;
        }
        if ((n < D_00754A30[i]) || (n > D_00754A50[i])) {
            goto err;
        }
    }

    if (a[o] == 'Z') {
        o++;
    } else if ((a[o] == '+') || (a[o] == '-')) {
        o++;
        if ((o + 4) > l) {
            goto err;
        }
        for (i = 6; i < 8; i++) {
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = a[o] - '0';
            o++;
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = ((n * 10) + a[o]) - '0';
            if ((n < D_00754A30[i]) || (n > D_00754A50[i])) {
                goto err;
            }
            o++;
        }
    }
    return o == l;
err:
    return 0;
}
