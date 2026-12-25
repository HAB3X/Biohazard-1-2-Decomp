// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_read_item.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c).
   BER_read_item: decodes one item's tag and length from a buffer.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

/* Reads one packed item's header from bytes: its class and kind number, then its length, and notes where its
   contents begin. Out: 0; 1 for a kind number too large; 2 when the data ends too soon; 3 for a length of more than
   8 bytes. A length byte of 0x80 marks an open-ended item, closed later by an end marker.
   @bug: a multi-byte tag ends at the first byte with bit 0x80 set, the opposite of BER's continuation bit.
   The numbers: the first byte's top 3 bits (0xe0) are the class and container marks, its low 5 bits (0x1f) the kind
   number, where 31 says "more bytes follow", 7 bits (0x7f) each; a kind number over 32 bits is too large (1). In the
   length byte, 0x80 says "a count of length bytes follows" (0x7f is the count).
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. BER_parse calls it for each
   item, while the online security code reads a certificate or key.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_read_item
int BER_read_item(BER_ITEM *item, unsigned char *buf, unsigned long len) {
    unsigned int pos;
    unsigned int tag;
    unsigned int n;
    unsigned int tagByte;
    unsigned int idByte;
    unsigned long contentLen; /* match: 64-bit content lengths of up to eight bytes */
    /* (Code note: the length is held in 8 bytes, so a length of up to 8 bytes fits.) */

    pos = 0;
    if (len < 2) {
        return 2;
    }

    /* The first byte: class and container marks, then the kind number, read on in 7-bit pieces when it is 31. */
    idByte = buf[pos++];
    item->flags = idByte & 0xe0;
    tag = idByte & 0x1f;
    if (tag == 31) {
        n = 0;
        tag = 0;
        if (pos >= len) {
            return 2;
        }
        for (;;) {
            tagByte = buf[pos++];
            tag = tag | (tagByte & 0x7f);
            if (tagByte & 0x80) {
                break;
            }
            n += 7;
            if (n > 32) {
                return 1;
            }
            tag = tag << 7;
            if (pos >= len) {
                return 2;
            }
        }
    }
    item->tag = tag;

    if (pos >= len) {
        return 2;
    }
    /* The length: under 0x80, the byte is the length; 0x80 alone marks an open-ended item (flag 2, and state 8: the
       length must be worked out later); otherwise it counts the length bytes that follow, highest first. */
    contentLen = buf[pos++];
    if (contentLen & 0x80) {
        contentLen = contentLen & 0x7f;
        if (contentLen == 0) {
            item->flags = item->flags | 2;
            item->state = item->state | 8;
        } else {
            if (contentLen > 8) {
                return 3;
            }
            if (pos + contentLen >= len) {
                return 2;
            }
            n = contentLen;
            contentLen = buf[pos++];
            while (--n != 0) {
                contentLen = (contentLen << 8) | buf[pos++];
            }
        }
    }

    /* Note the length, where the contents start, and the header's size. */
    item->len = contentLen;
    item->data = buf + pos;
    item->lenOfLen = pos;
    return 0;
}
