// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > asn1 > a_type_d2i_asn1_type.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_type.c).
   d2i_ASN1_TYPE: decodes a value of any of the supported universal types; sets and sequences are kept whole.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - any-kind holder: a record that holds one packed value of any kind, with its kind number.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/asn1/a_type.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/asn1/asn1_mac.h"
#line 11 /* the line number is part of the binary */
#ifndef NOPROTO

void ASN1_TYPE_component_free(ASN1_TYPE *a);

#else

void ASN1_TYPE_component_free();

#endif

/* Reads one packed item of whatever kind it turns out to be into an any-kind holder, using the reader for that kind;
   sets and sequences are kept whole, as bytes. Out: the holder, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_type.c d2i_ASN1_TYPE
#line 91

ASN1_TYPE *d2i_ASN1_TYPE(a, pp, length)
ASN1_TYPE **a;
unsigned char **pp;
long length;
{
    ASN1_TYPE *ret = NULL;
    unsigned char *q, *p, *max;
    int inf, tag, xclass;
    long len;

    if ((a == NULL) || ((*a) == NULL)) {
        if ((ret = ASN1_TYPE_new()) == NULL) {
            goto err;
        }
    } else {
        ret = (*a);
    }

    p = *pp;
    q = p;
    max = (p + length);

    inf = ASN1_get_object(&q, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        goto err;
    }

    ASN1_TYPE_component_free(ret);

    switch (tag) {
    case V_ASN1_NULL:
        p = q;
        ret->value.ptr = NULL;
        break;
    case V_ASN1_INTEGER:
        if ((ret->value.integer = d2i_ASN1_INTEGER(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_BIT_STRING:
        if ((ret->value.bit_string = d2i_ASN1_BIT_STRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_OCTET_STRING:
        if ((ret->value.octet_string = d2i_ASN1_OCTET_STRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_OBJECT:
        if ((ret->value.object = d2i_ASN1_OBJECT(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_PRINTABLESTRING:
        if ((ret->value.printablestring = d2i_ASN1_PRINTABLESTRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_T61STRING:
        if ((ret->value.t61string = M_d2i_ASN1_T61STRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_IA5STRING:
        if ((ret->value.ia5string = M_d2i_ASN1_IA5STRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_GENERALSTRING:
        if ((ret->value.generalstring = M_d2i_ASN1_GENERALSTRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_UNIVERSALSTRING:
        if ((ret->value.universalstring = M_d2i_ASN1_UNIVERSALSTRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_BMPSTRING:
        if ((ret->value.bmpstring = M_d2i_ASN1_BMPSTRING(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_UTCTIME:
        if ((ret->value.utctime = d2i_ASN1_UTCTIME(NULL, &p, max - p)) == NULL) {
            goto err;
        }
        break;
    case V_ASN1_SET:
    case V_ASN1_SEQUENCE:
        /* Sets and sequences are left complete */
        /* match: the library also rejects a content longer than what is left */
        if (len > max - p) {
            ASN1err(ASN1_F_D2I_ASN1_TYPE, 137);
            goto err;
        }
        if ((ret->value.set = ASN1_STRING_new()) == NULL) {
            goto err;
        }
        ret->value.set->type = tag;
        len += (q - p);
        if (!ASN1_STRING_set(ret->value.set, p, (int)len)) {
            goto err;
        }
        p += len;
        break;
    default:
        ASN1err(ASN1_F_D2I_ASN1_TYPE, ASN1_R_BAD_TYPE);
        goto err;
    }

    ret->type = tag;
    if (a != NULL) {
        (*a) = ret;
    }
    *pp = p;
    return (ret);
err:
    if ((ret != NULL) && ((a == NULL) || (*a != ret))) {
        ASN1_TYPE_free(ret);
    }
    return (NULL);
}

void ASN1_TYPE_component_free();
