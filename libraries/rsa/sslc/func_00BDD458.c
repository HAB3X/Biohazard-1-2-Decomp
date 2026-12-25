// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD458.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   cleanup: frees one entry of a certificate store while the store is emptied.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD458.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* X509_OBJECT */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 data;
} StoreObject;

M2C_UNK R_free(void *);

M2C_UNK X509_free(s32);

/* Frees one entry while a certificate store is being emptied: the certificate inside it, then the entry.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. X509_STORE_free hands it to lh_doall,
   which runs it on every entry.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD458.c func_00BDD458
void cleanup(void *object) {
    if (((StoreObject *)object)->type == 1) {
        X509_free(((StoreObject *)object)->data);
    }
    R_free(object);
}
