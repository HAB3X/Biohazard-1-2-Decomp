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
