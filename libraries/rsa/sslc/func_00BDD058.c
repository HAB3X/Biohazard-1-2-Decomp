// cc: ee-gcc2.96 -O2 -fno-optimize-sibling-calls
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD058.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD058.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a certificate, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void **sig_alg; /* its first word is the algorithm's object */
} CertSig;

extern s32 OBJ_obj2nid(void *);

extern s32 EVP_PKEY_type(s32);

/* Works out the basic kind of key a certificate was signed with, and then drops it: it hands nothing back.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD058.c func_00BDD058
void X509_get_signature_type(void *cert) {
    EVP_PKEY_type(OBJ_obj2nid(*((CertSig *)cert)->sig_alg));
}
