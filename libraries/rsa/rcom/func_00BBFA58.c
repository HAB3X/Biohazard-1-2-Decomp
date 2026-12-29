// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BBFA58.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A named value is a record of two
   name numbers, a kind and some bytes; the library keeps the numbers of a key this way.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBFA58.c.
   The words these comments use are explained in libraries/README.md. */

#include <string.h>
#include "rcom/r_com.h"
#include "rcom/r_eitems.h"

/* Makes an empty named-value record (24 bytes, all 0) and marks it as made by the library (mark 1), so freeing it frees
   the record too. Out: the record, or nothing when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BBFA58.c func_00BBFA58
R_EITEM *R_EITEM_new(void) {
    R_EITEM *item;

    item = (R_EITEM *)R_malloc(sizeof(R_EITEM));
    if (item == 0) {
        return 0;
    }
    memset(item, 0, sizeof(R_EITEM));
    item->flags = 1;
    return item;
}
