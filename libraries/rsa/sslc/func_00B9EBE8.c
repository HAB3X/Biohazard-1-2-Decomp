// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9EBE8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_UTCTIME.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EBE8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - string record: a record holding a run of bytes, its length and its kind.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

extern void ASN1_STRING_free(ASN1_STRING *a);

extern ASN1_STRING *d2i_ASN1_bytes(ASN1_STRING **a, unsigned char **pp, long length, int Ptag, int Pclass);

extern int ASN1_UTCTIME_check(ASN1_STRING *d);

/* Reads a packed short date and time (kind 23, a text such as "991231235959Z") into a string record and checks it is
   well formed. Out: the record, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9EBE8.c func_00B9EBE8
ASN1_STRING *d2i_ASN1_UTCTIME(ASN1_STRING **a, unsigned char **pp, long length) {
    ASN1_STRING *ret = (void *)0;
    ret = (ASN1_STRING *)d2i_ASN1_bytes((ASN1_STRING **)a, pp, length, 23, 0x00);
    if (ret == ((void *)0)) {
        ERR_put_error(13, 135, 4, (void *)0, 0);
        return (void *)0;
    }
    if (!ASN1_UTCTIME_check(ret)) {
        ERR_put_error(13, 135, 123, (void *)0, 0);
        goto err;
    }
    return ret;
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        ASN1_STRING_free((ASN1_STRING *)ret);
    }

    return (void *)0;
}
