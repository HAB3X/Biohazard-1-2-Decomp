// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_item.c). */
/*
 * The BER item tree of RCOM: computing the lengths of a tree (BER_ITEMS_recalc_length) and writing
 * it back as DER (BER_ITEMS_encode).
 */
/* Recomputes the BER lengths of the tree rooted at root, walking it without recursion: down to the
 * first child, across to the next sibling, up to the parent (goingUp tells from where the walk came).
 * A constructed item (or one with a prefix byte) starts its length at 1 or 0 and goes down; the
 * others add their content and header length to the parent, or to the total at the root. */

#include <string.h>

#include "openbn/rcom-1.1.0/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

int ber_len_of_len(BER_ITEM *item);

int ber_len_of_len(BER_ITEM *item);

int ber_header_write(unsigned char *buf, BER_ITEM *item);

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
            if (cur->state & 0x8)
                return 12;

            if (buf + (unsigned int)cur->len + cur->lenOfLen > bufEnd)
                return 2;

            if (!(cur->flags & 0x8))
                buf = buf + ber_header_write((unsigned char *)buf, cur);

            len = cur->len;
            if ((cur->state & 0x4) && len != 0) {
                *buf++ = cur->prefix;
                len--;
            }

            if (!(cur->flags & 0x8) && (*(unsigned long *)&cur->tag & 0x2400000000UL) /* match: both kinds of flag in one load */) {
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
        if (cur == 0)
            break;
    }

    *outLen = buf - bufStart;
    return 0;
}

/* Writes the DER header of the item into buf: the identifier, the tag in base 128, then the length
 * (0x50 for the indefinite form, short form below 128, otherwise long form). Returns the bytes
 * written. `constructed` is computed and not used. */
/* Writes the identifier and length octets of item at buf; returns how many. */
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
        if (tag >= 0x4000)
            *p++ = (tag >> 14) & 0x7f;
        if (tag >= 0x80)
            *p++ = (tag >> 7) & 0x7f;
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
