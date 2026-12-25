// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDE028.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_set_default_paths: adds the file and directory lookups with SSLeay's default locations.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE028.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

extern void ERR_clear_error(void);

extern X509_LOOKUP *X509_STORE_add_lookup(X509_STORE *v, X509_LOOKUP_METHOD *m);

extern X509_LOOKUP_METHOD *X509_LOOKUP_hash_dir(void);

extern X509_LOOKUP_METHOD *X509_LOOKUP_file(void);

extern int X509_LOOKUP_ctrl(X509_LOOKUP *ctx, int cmd, char *argc, long argl, char **ret);

/* Points a store at the standard file and the standard folder of trusted certificates. Out: 1, or 0 when a look-up
   cannot be added.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDE028.c func_00BDE028
int X509_STORE_set_default_paths(X509_STORE *ctx) {
    X509_LOOKUP *lookup;
    lookup = X509_STORE_add_lookup(ctx, X509_LOOKUP_file());
    if (lookup == 0) {
        return 0;
    }
    X509_LOOKUP_ctrl(lookup, 1, (void *)0, (long)3, (void *)0);
    lookup = X509_STORE_add_lookup(ctx, X509_LOOKUP_hash_dir());
    if (lookup == 0) {
        return 0;
    }
    X509_LOOKUP_ctrl(lookup, 2, (void *)0, (long)3, (void *)0);
    ERR_clear_error();
    return 1;
}
