// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_eitem_copy.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitem_copy.c).
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/* Copies one named value into another, with its own copy of the bytes when the source owns its bytes or the caller asks
   for a copy (flag 2), then copies the value's kind, which the filling step clears. Out: 0, or 1 when memory runs out.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitem_copy.c R_EITEM_copy
int R_EITEM_copy(R_EITEM *dst, R_EITEM *src, int otherFlags) {
    int ret;
    int mode;

    if ((src->flags & 2) || (otherFlags & 2)) {
        mode = 2;
    } else {
        mode = 0;
    }

    ret = R_EITEM_set(dst, src->key1, src->key2, src->data, src->length, mode);
    dst->type = src->type;
    return ret;
}

/* Checks that a list of named values holds every kind in a given list of kinds. pk_rsa_sslc_init uses it to tell a full
   private key from a public one. Out: 0 when all are there, or the first look-up's error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitem_copy.c R_EITEMS_check_list
int R_EITEMS_check_list(void *eitems, int cap, int *typeList) {
    int index = 0;
    int ret;
    R_EITEM *item;

    while (*typeList != 0) {
        ret = R_EITEMS_find_item(eitems, cap, *typeList, &index, &item, 4);
        if (ret != 0) {
            return ret;
        }
        typeList++;
    }
    return 0;
}
