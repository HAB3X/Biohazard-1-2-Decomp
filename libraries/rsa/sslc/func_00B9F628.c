// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F628.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_STRING_type_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F628.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - string record: a record holding a run of bytes, its length and its kind.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

/* Makes an empty string record of a given kind number (such as 4 for bytes or 19 for printable text). Out: the record,
   or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F628.c func_00B9F628
ASN1_STRING *ASN1_STRING_type_new(int type) {
    ASN1_STRING *ret;
    ret = (ASN1_STRING *)R_malloc(sizeof(ASN1_STRING));
    if (ret == ((void *)0)) {
        ERR_put_error(13, 116, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    ret->length = 0;
    ret->type = type;
    ret->data = (void *)0;
    ret->flags = 0;
    return ret;
}
