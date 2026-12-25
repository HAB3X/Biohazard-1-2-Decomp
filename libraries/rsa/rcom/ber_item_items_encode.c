// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_item_items_encode.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_item.c).
   BER_ITEMS_encode writes a BER item tree as bytes, walking it without recursion; ber_header_write writes one item's
   header.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

int ber_header_write(unsigned char *buf, BER_ITEM *item);

/* Writes a tree of packed items out as bytes, walking the tree without calling itself: each item writes its header,
   then its children or its contents, then moves to its next neighbour or back up to its parent. In: `root`; `buf`,
   `bufLen`, where to write; `outLen`, set to the bytes written. Out: 0; 2 when the memory is too small; 12 when an
   item's length has not been worked out.
   The marks: state 0x8, the length still needs working out; state 0x4, the item keeps its first content byte apart
   (the "prefix"); flags 0x8, the item is written as it is, with no header of its own; flags 0x20 (a container) or
   0x04, the item holds child items.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. OP_CTX_encode calls it while
   the online security code packs a certificate request or key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_item.c BER_ITEMS_encode
int BER_ITEMS_encode(BER_ITEM *root, char *buf, long *outLen, long bufLen) {
    BER_ITEM *cur;
    char *bufEnd;
    char *bufStart;
    unsigned long len;
    int goingUp;

    bufStart = buf;
    goingUp = 0;
    bufEnd = buf + (int)bufLen;
    cur = root;

    for (;;) {
        /* Coming down to an item: check it, write its header and its kept-apart first byte. */
        if (!goingUp) {
            if (cur->state & 0x8) {
                return 12;
            }

            if (buf + (unsigned int)cur->len + cur->lenOfLen > bufEnd) {
                return 2;
            }

            if (!(cur->flags & 0x8)) {
                buf = buf + ber_header_write((unsigned char *)buf, cur);
            }

            len = cur->len;
            if ((cur->state & 0x4) && len != 0) {
                *buf++ = cur->prefix;
                len--;
            }

            /* An item with children: go down to the first child. Otherwise copy its contents. (The 8-byte read from
               `tag` takes in the flags byte: 0x2400000000 is flags 0x20 or 0x04.) */
            if (!(cur->flags & 0x8) &&
                (*(unsigned long *)&cur->tag & 0x2400000000UL) /* match: both kinds of flag in one load */) {
                if (cur->child != 0) {
                    cur = cur->child;
                    continue;
                }
            } else {
                if (len != 0) {
                    memcpy(buf, cur->data, (int)len);
                    buf = buf + (int)len;
                }
            }
        }

        /* Then on to the next neighbour, or back up to the parent; the root's parent (none) ends the walk. */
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

    *outLen = buf - bufStart;
    return 0;
}

/* Writes one packed item's header: the class and kind number (in 7-bit pieces when it is 31 or more), then the
   length (one byte when under 128, otherwise a count byte and up to four length bytes). Out: the bytes written.
   @bug: the indefinite length is written as 80 (0x50) instead of 0x80, and multi-byte tags never get a continuation
   or end bit, so BER_read_item cannot read them back.
   The numbers: flags 0xe0 are the class and container bits of the first byte; 0x1f in its low 5 bits says "the kind
   number follows"; 0x7f takes 7 bits of the kind number; flag 0x2 marks an open-ended length; 0x80 added to the
   count byte says "a count of length bytes follows".
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BER_ITEMS_encode calls it for
   each item.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_item.c ber_header_write
int ber_header_write(unsigned char *buf, BER_ITEM *item) {
    unsigned char *p = buf;
    unsigned int tag = item->tag;
    unsigned int cls = item->flags & 0xe0;
    unsigned long len;
    unsigned char *lenPos;
    int n;

    /* The first byte, and the kind number's extra bytes when it is 31 or more. */
    if (tag < 31) {
        *p++ = cls | tag;
    } else {
        cls |= 0x1f;
        *p++ = cls;
        if (tag >= 0x4000) {
            *p++ = (tag >> 14) & 0x7f;
        }
        if (tag >= 0x80) {
            *p++ = (tag >> 7) & 0x7f;
        }
        *p++ = tag & 0x7f;
    }
    /* The length: one byte, or a count byte and the length bytes, highest first. */
    len = item->len;
    if (item->flags & 0x2) {
        *p = 80;
    } else if (len < 0x80) {
        *p = len;
    } else {
        lenPos = p++;
        n = 1;
        if (len > 0xffffff) {
            *p++ = len >> 24;
            n = 2;
        }
        if (len > 0xffff) {
            n++;
            *p++ = len >> 16;
        }
        if (len >= 0x100) {
            n++;
            *p++ = len >> 8;
        }
        *p = len;
        *lenPos = n | 0x80;
    }
    p++;
    return p - buf;
}
