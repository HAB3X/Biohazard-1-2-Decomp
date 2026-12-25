// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BDD788.c */
/* netdnas: adds a certificate to a certificate store. Returns 0, with an error reported, when memory runs out or the
   store already holds it. The source path is ./crypto/x509/x509_st.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD788.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - lock: a mark that stops two jobs changing the same record at once.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - open-bn: the published source of Sony's BB Navigator, which includes this library's source.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E3848 func_006D2F80
#define func_0070CD30 func_006FC468
#define func_0070CD50 func_006FC488
#define D_00779728 f2_D_0074FA28
#define func_006E61C0 func_006D58F8
#define func_006E62B0 func_006D59E8
#define func_006F0700 func_006DFE38
#define func_006F0A40 func_006E0178
#define func_006F09F0 func_006E0128
#endif

#include "ssl/netdnas_sslc.h"

extern void func_0070CD30(X509_OBJECT *object); /* likely X509_OBJECT_up_ref_count */
extern char D_00779728[];                       /* "./crypto/x509/../../crypto/x509/x509_st.c" */

/* The error numbers are the library's: part 11 (certificates), function 232, and reason 0x21 (no memory) or 155
   (already in the store). */
/* Adds a certificate to a store of trusted certificates (the certificates the game checks servers against). It wraps
   the certificate in a store entry, counts a user of it and puts it in the store's table, holding the stores' lock.
   When the same certificate was already there, the new entry is taken out and freed and the old one put back. Out: 1;
   0 when no certificate is given, when memory runs out or when it was already there (the last two noted as errors).
   Likely library name: X509_STORE_add_cert (the library's published source in open-bn has the same steps and error
   numbers).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD788.c func_00BDD788
int func_0070CE98(X509_STORE *ctx, X509 *x) {
    X509_OBJECT *obj;
    X509_OBJECT *r;
    int ret = 1;
    if (x == 0) {
        return 0;
    }
    obj = (X509_OBJECT *)func_006F09F0(sizeof(X509_OBJECT));
    if (obj == 0) {
        func_006E3848(11, 232, 1 | 32, 0, 0);
        return 0;
    }
    obj->type = 1;
    obj->data.x509 = x;
    func_006F0700(1 | 8, 11, D_00779728, 72);
    func_0070CD30(obj);
    r = (X509_OBJECT *)func_006E61C0(ctx->certs, (char *)obj);
    if (r != 0) {
        func_006E62B0(ctx->certs, (char *)obj);
        func_0070CD50(obj);
        func_006F0A40(obj);
        func_006E61C0(ctx->certs, (char *)r);
        func_006E3848(11, 232, 155, 0, 0);
        ret = 0;
    }
    func_006F0700(2 | 8, 11, D_00779728, 87);
    return ret;
}
