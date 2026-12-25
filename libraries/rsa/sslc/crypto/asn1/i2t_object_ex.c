// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > asn1 > i2t_object_ex.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (i2t_object_ex.c). i2t_ASN1_OBJECT_ex: the SSL-C variant of
   i2t_ASN1_OBJECT, which always writes the numeric form of the OID.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/buffer/buffer.h"
#include "ssl/crypto/x509/x509_2.h"

const char D_0071B2E8[] = "%d.%ld";

const char D_0071B2F0[] = ".%ld";

/* Writes a name record (the numbered identifier the rules give every kind of thing) as its dotted numbers only, such
   as "2.5.4.3", without looking for a known name; the packed form stores the numbers 7 bits a byte. Out: the number of
   characters of the full text, or 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/i2t_object_ex.c i2t_ASN1_OBJECT_ex
int i2t_ASN1_OBJECT_ex(buf, buf_len, a)
char *buf;
int buf_len;
ASN1_OBJECT *a;
{
    int i, idx = 0, n = 0, len;
    unsigned long l;
    unsigned char *p;
    char tbuf[32];

    if (buf_len <= 0) {
        return (0);
    }

    if ((a == NULL) || (a->data == NULL)) {
        buf[0] = '\0';
        return (0);
    }

    len = a->length;
    p = a->data;

    idx = 0;
    l = 0;
    while (idx < a->length) {
        l |= (p[idx] & 0x7f);
        if (!(p[idx] & 0x80)) {
            break;
        }
        l <<= 7L;
        idx++;
    }
    idx++;
    i = (int)(l / 40);
    if (i > 2) {
        i = 2;
    }
    l -= (long)(i * 40);

    sprintf(tbuf, D_0071B2E8 /* "%d.%ld" */, i, l);
    i = strlen(tbuf);
    strncpy(buf, tbuf, buf_len);
    buf_len -= i;
    buf += i;
    n += i;

    l = 0;
    for (; idx < len; idx++) {
        l |= p[idx] & 0x7f;
        if (!(p[idx] & 0x80)) {
            sprintf(tbuf, D_0071B2F0 /* ".%ld" */, l);
            i = strlen(tbuf);
            if (buf_len > 0) {
                strncpy(buf, tbuf, buf_len);
            }
            buf_len -= i;
            buf += i;
            n += i;
            l = 0;
        }
        l <<= 7L;
    }

    buf[buf_len - 1] = '\0';
    return (n);
}
