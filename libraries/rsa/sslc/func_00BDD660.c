// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD660.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_get_by_subject: finds a certificate or revocation list by subject in the store's cache, then through
   its lookups, and adds a reference.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD660.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   revocation list (CRL): a signed list of certificates withdrawn before they ran out; LHASH: SSL-C's hash table, which
   grows and shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

extern int X509_LOOKUP_by_subject(X509_LOOKUP *ctx, int type, X509_NAME *name, X509_OBJECT *ret);

extern void X509_OBJECT_up_ref_count(X509_OBJECT *a);

extern X509_OBJECT *X509_OBJECT_retrieve_by_subject(LHASH *h, int type, X509_NAME *name);

/* Finds a trusted certificate by its owner's name: in the store's own table first, then by asking each of the
   store's look-ups to load it. Out: 1 when found, 0 when not, less than 0 on an error.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_verify_cert.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD660.c func_00BDD660
int X509_STORE_get_by_subject(X509_STORE_CTX *vs, int type, X509_NAME *name, X509_OBJECT *ret) {
    X509_STORE *ctx = vs->ctx;
    X509_LOOKUP *lu;
    X509_OBJECT stmp;
    X509_OBJECT *tmp;
    int i;
    int j;
    /* Look in the store's own table first. */
    tmp = X509_OBJECT_retrieve_by_subject(ctx->certs, type, name);
    if (tmp == 0) {
        /* Not there: ask each look-up in turn, from the one the last call stopped at. Below 0 is "ask again later":
           keep the place and pass the answer on. The first that finds it ends the search. */
        for (i = vs->current_method; i < ctx->get_cert_methods->num; i++) {
            lu = (X509_LOOKUP *)ctx->get_cert_methods->data[i];
            j = X509_LOOKUP_by_subject(lu, type, name, &stmp);
            if (j < 0) {
                vs->current_method = j;
                return j;
            } else if (j) {
                tmp = &stmp;
                break;
            }
        }

        /* Start from the first look-up next time; nothing found gives 0. */
        vs->current_method = 0;
        if (tmp == 0) {
            return 0;
        }
    }
    /* Copy what was found to the caller and count one more user of it. Out: 1. */
    ret->type = tmp->type;
    ret->data.ptr = tmp->data.ptr;
    X509_OBJECT_up_ref_count(ret);
    return 1;
}
