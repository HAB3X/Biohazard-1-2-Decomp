// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_parse.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_parse.c). BER_parse: builds the BER item tree of
   an encoding.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

/* Reads packed bytes into a tree of items. In: `sk`, the list the items are made in; `data`, `dataLen`, the bytes;
   `outConsumed`, set to the bytes used. Out: 0; 2 when the data ends too soon; 3 for a length that cannot be right;
   11 or 12 for an end marker or an open-ended length where none is allowed. It works as two alternating steps: step
   1 reads one item's header and hangs it under its parent or beside its neighbour, going down into containers; step
   2 climbs back up when a container's contents are used up.
   Working values: `flagA`, this item's length is open-ended (flag 0x2: closed by an end marker, not a count);
   `flagB`, its parent's length is open-ended; `flagC`, this item is a container (flag 0x20); `limit`, where the
   parent's contents end. An end marker is an item of kind 0, length 0, universal class (flags 0xc0 clear).
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. OP_CTX_decode calls it while
   the online security code reads a certificate or key, as the game connects online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_parse.c BER_parse
int BER_parse(BER_ITEMS_SK *sk, char *data, long dataLen, long *outConsumed) {
    int parentIdx;
    int newIdx;
    BER_ITEM *parent = 0;
    BER_ITEM *item = 0;
    int status = 999;
    int state;
    char *p = data;
    char *end = p + (int)dataLen;
    char *limit = end;
    int flagA = 0;
    int flagB = 0;
    int flagC = 0;
    int descend;

    state = 1;
    descend = 1;
    parentIdx = -1;
    flagB = 0;

    for (;;) {
        switch (state) {
        /* Step 1. Take a new item from the list and read its header. */
        case 1:
            status = BER_ITEMS_SK_get(sk, &newIdx);
            if (status != 0) {
                goto ret;
            }

            item = sk->arr + newIdx;
            status = BER_read_item(item, p, limit - p);
            if (status != 0) {
                goto ret;
            }

            flagA = item->flags & 0x2;
            flagC = item->flags & 0x20;
            p += item->lenOfLen;

            if (parentIdx == -1) {
                parent = 0;
            } else {
                parent = sk->arr + parentIdx;
            }

            /* Hang it in the tree: as the first child of the item before (going down), or as its next neighbour. */
            if (descend) {
                item->parent = parent;
                if (parent != 0) {
                    parent->child = item;
                    if (!flagB) {
                        limit = (char *)parent->data + parent->len;
                        /* A length so big that the end comes out before the start is bad data (3). */
                        if (limit < (char *)parent->data) {
                            status = 3;
                            goto ret;
                        }
                    }
                    flagB = parent->flags & 0x2;
                } else {
                    flagB = 0;
                }
                item->next = 0;
            } else {
                item->parent = parent->parent;
                item->next = 0;
                parent->next = item;
            }

            descend = 0;
            parent = item;
            parentIdx = newIdx;

            /* An end marker: it closes an open-ended parent (whose length is now known), so climb up; anywhere else it
               is bad data (11). */
            if (parent->tag == 0 && parent->len == 0 && !(parent->flags & 0xc0)) {
                if (flagB) {
                    parent->parent->len = p - (char *)parent->parent->data;
                    state = 2;
                    break;
                } else {
                    status = 11;
                    goto ret;
                }
            }

            /* A container with contents: go down into it next. Otherwise step over its contents. */
            if (flagC && (flagA || parent->len)) {
                flagB = flagA;
                descend = 1;
            } else {
                p += parent->len;
                if (p < data) {
                    status = 3;
                    goto ret;
                }
            }

            /* Past the parent's end: the data ended too soon (2). At the end exactly: climb up. An open-ended length
               on something that is not a container is not allowed (12). */
            if (p > limit) {
                status = 2;
                goto ret;
            }

            if (p == limit) {
                state = 2;
            } else {
                state = 1;
            }

            if (flagA && !flagC) {
                status = 12;
                goto ret;
            }
            break;

        /* Step 2. Climb back up one level; at the top the whole tree is read. Then find where the new parent's
           contents end, and carry on reading there or climb again. */
        case 2:
            parentIdx += parent->parent - parent;
            parent = parent->parent;
            descend = 0;
            if (parent == 0) {
                status = 0;
                goto done;
            }

            if (parent->parent != 0) {
                flagB = parent->parent->flags & 0x2;
                if (flagB) {
                    limit = end;
                } else {
                    limit = (char *)parent->parent->data + parent->parent->len;
                    if (limit < (char *)parent->parent->data) {
                        status = 3;
                        goto ret;
                    }
                }
            } else {
                flagB = 0;
                limit = end;
            }

            if (limit < p) {
                status = 2;
                goto ret;
            }

            if (limit == p) {
                state = 2;
                break;
            } else {
                state = 1;
                break;
            }
            break;

        default:
            break;
        }
    }

done:
    if (outConsumed != 0) {
        *outConsumed = p - data;
    }
ret:
    return status;
}
