// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BE1A28.c */
/* netdnas: allocates an empty to-be-signed part of a certificate revocation list. SSL-C 2.1.0, the overlay's SSL
   library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1A28.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - string record: a record holding a run of bytes, its length and its kind.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - @bug: a mistake in the original code, kept because the game has it.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E3848 func_006D2F80
#define D_00710B90 func_007002C8
#define func_006CFFC0 func_006BF6F8
#define func_006D08D8 func_006C0010
#define func_006F09F0 func_006E0128
#define func_0070F0D0 func_006FE808
#define func_00709688 func_006F8DC0
#endif

#include "ssl/netdnas_sslc.h"

extern ASN1_STRING *func_006CFFC0(int type);                /* likely ASN1_STRING_type_new; 0x17 is UTCTime */
extern X509_ALGOR *func_0070F0D0(void);                     /* likely X509_ALGOR_new */
extern int D_00710B90(X509_REVOKED **a, X509_REVOKED **b);  /* orders revoked entries */

/* @bug: when memory runs out for a later part, the record and the parts made so far are never freed (a memory leak),
   and no error is noted. */
/* Makes an empty record for the main body of a list of withdrawn certificates, with its parts: a signing method, an
   issuer's name, a date (kind 23, 0x17: a short date and time), and two empty lists, the withdrawn entries (sorted by
   their place in the original list) and the extra fields. Out: the record, or nothing when memory runs out; only a
   failure for the record itself notes an error (part 13, packed items; function 205).
   Likely library name: X509_CRL_INFO_new (SSLeay's x_crl.c function makes the same parts).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE1A28.c func_00BE1A28
X509_CRL_INFO *func_007108E0() {
    X509_CRL_INFO *ret = NULL;
    ASN1_CTX c;
    if ((ret = (X509_CRL_INFO *)func_006F09F0(sizeof(X509_CRL_INFO))) == NULL) {
        c.line = 218;
        goto err2;
    }
    ret->version = NULL;
    if ((ret->sig_alg = func_0070F0D0()) == NULL) {
        return NULL;
    }
    if ((ret->issuer = func_006D08D8()) == NULL) {
        return NULL;
    }
    if ((ret->lastUpdate = (ASN1_STRING *)func_006CFFC0(23)) == NULL) {
        return NULL;
    }
    ret->nextUpdate = NULL;
    if ((ret->revoked = func_00709688(NULL)) == NULL) {
        return NULL;
    }
    if ((ret->extensions = func_00709688(NULL)) == NULL) {
        return NULL;
    }
    ret->revoked->comp = (int (*)())D_00710B90;
    return ret;
err2:
    func_006E3848(13, 205, 1 | 32, NULL, 0);

    return NULL;
}
