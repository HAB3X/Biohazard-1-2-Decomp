// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BBFA58_1.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A named value is a record of two
   name numbers, a kind and some bytes; the library keeps the numbers of a key this way.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBFA58.c.
   The words these comments use are explained in libraries/README.md. */

#include <string.h>
#include "rcom/r_com.h"
#include "rcom/r_eitems.h"

/* Makes an empty list of named values: a 24-byte list record, all 0, marked as made by the library (mark 1), so freeing
   the list frees the record too. Out: the record, or nothing when
   memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BBFA58.c func_00BBFA58
void *R_EITEMS_new(void) {
    R_EITEMS *items;

    items = (R_EITEMS *)R_malloc(sizeof(R_EITEMS));
    if (items == 0) {
        return 0;
    }
    memset(items, 0, sizeof(R_EITEMS));
    items->flags = 1;
    return items;
}
