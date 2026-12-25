// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_item_items_recalc_length.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_item.c).
   BER_ITEMS_recalc_length: recomputes the content and header lengths of a BER item tree and returns the total.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define ber_len_of_len ber_header_len
#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

int ber_len_of_len(BER_ITEM *item);

/* Works out the lengths of every item in a tree again, from the bottom up, walking the tree without calling itself:
   a container's length is the sum of its children's headers and contents. Out: the length of the whole tree in
   bytes.
   The marks: flags 0x8, the item is written as it is (its header counts as 0 bytes); flags 0x20 (a container) or
   0x04, the item holds child items; state 0x4, the item keeps its first content byte apart, which counts 1; state
   0x8, the length needs working out (cleared here: 0xf7 keeps every other mark).
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. OP_CTX_encode calls it while
   the online security code packs a certificate request or key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_item.c BER_ITEMS_recalc_length
unsigned long BER_ITEMS_recalc_length(BER_ITEM *root) {
    BER_ITEM *cur;
    BER_ITEM *saved;
    int goingUp;
    unsigned long totalLen;

    goingUp = 0;
    totalLen = 0;
    cur = root;

    for (;;) {
        /* Coming down to an item with children: start its length again (1 for a kept-apart first byte) and go down. */
        if (!goingUp) {
            if (!(cur->flags & 0x8)) {
                if ((cur->flags & 0x20) || (cur->flags & 0x4)) {
                    if (cur->state & 0x4) {
                        cur->len = 1;
                    } else {
                        cur->len = 0;
                    }
                    cur->lenOfLen = 0;
                    if (cur->child != 0) {
                        cur = cur->child;
                        continue;
                    }
                }
            }
        }

        /* The item is complete: work out its header's size, mark its length done, and add both to its parent (or to
           the total, for the root). */
        if (cur->flags & 0x8) {
            cur->lenOfLen = 0;
        } else {
            cur->lenOfLen = ber_len_of_len(cur);
        }
        cur->state = cur->state & 0xf7;

        if (cur->parent != 0) {
            cur->parent->len += cur->lenOfLen + cur->len;
        } else {
            totalLen += cur->len + cur->lenOfLen;
        }

        /* On to the next neighbour, or back up to the parent. */
        saved = cur;
        if (cur->next != 0) {
            goingUp = 0;
            cur = cur->next;
        } else {
            goingUp = 1;
            cur = cur->parent;
        }

        if (cur == 0) {
            break;
        }
    }

    return totalLen;
}

int ber_len_of_len(BER_ITEM *item);
