// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_eitem.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitem.c). The R_EITEM items of RCOM: the list of
   type-coded extra items that replaces the BIGNUM fields of the key objects (R_EITEM_init, R_EITEM_set, R_EITEMS_dup,
   R_EITEM_free).
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_com.h"
#include "rcom/r_eitems.h"
#include <string.h>
#include "rcom/r_eitem.h"

/* Clears a named-value record. (A named value is a record holding some bytes under two identifying numbers; keys are
   passed around as lists of them.) DH_get uses it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitem.c R_EITEM_init
void R_EITEM_init(R_EITEM *item) {
    memset(item, 0, 24);
}

/* Fills a named-value record: its two identifying numbers, its bytes and their length. When asked (mode 2), it keeps
   its own copy of the bytes (freeing an older copy); otherwise it only points at them. Out: 0, or 1 when memory runs
   out.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitem.c R_EITEM_set
#line 21

int R_EITEM_set(R_EITEM *item, int key1, int key2, unsigned char *data, unsigned int length, int mode) {
    unsigned char *newbuf;

    if (mode & 2) {
        if (data != 0) {
            if (length != 0) {
                if ((newbuf = (unsigned char *)R_malloc(length)) == 0) {
                    return 1;
                }
                memcpy(newbuf, data, length);
                if (item->data != 0) {
                    if (item->flags & 2) {
                        R_free(item->data);
                    }
                }
                item->data = newbuf;
                item->flags = item->flags | 2;
                goto join;
            }
        }
    }

    if (item->data != 0) {
        if (item->flags & 2) {
            R_free(item->data);
        }
    }
    item->data = data;
    item->flags = item->flags & ~2;

join:
    item->key1 = key1;
    item->key2 = key2;
    item->length = length;
    item->type = 0;
    return 0;
}

/* Adds a copy of every value in one list to another list, making the second list when none is given. DH_params_dup and
   RSA_dup use it. Out: the list, or 0 on failure.
   @bug: when an add fails, it frees the destination list even when the caller passed it in, so the caller's list is
   gone.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitem.c R_EITEMS_dup
R_EITEMS *R_EITEMS_dup(R_EITEMS *dst, R_EITEMS *src, int type) {
    int ret;
    int i;
    R_EITEMS *dstLocal;

    if (dst == 0) {
        dstLocal = R_EITEMS_new();
        if (dstLocal == 0) {
            return 0;
        }
    } else {
        dstLocal = dst;
    }

    for (i = 0; i < src->count; i++) {
        if (src->items[i] != 0) {
            ret = R_EITEMS_add_item(dstLocal, src->items[i], type);
            if (ret != 0) {
                goto fail;
            }
        }
    }
    return dstLocal;

fail:
    R_EITEMS_free(dstLocal);
    return 0;
}

/* Frees a named value's bytes, when it owns them (flag 2), and the record itself only when it was made with fresh
   memory (flag 1).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_eitem.c R_EITEM_free
#line 93

void R_EITEM_free(R_EITEM *item) {
    if (item->flags & 2) {
        if (item->data != 0) {
            R_free(item->data);
        }
    }
    if (item->flags & 1) {
        R_free(item);
    }
}
