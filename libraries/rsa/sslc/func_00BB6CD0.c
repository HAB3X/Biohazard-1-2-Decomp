// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB6CD0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   MD2_Final: pads, appends the checksum block and writes the 16-byte digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6CD0.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);

extern void md2_block(MD2_CTX *c, unsigned char *d);

/* Finishes an MD2 sum: adds the closing filling and the check block, and writes the 16-byte fingerprint.
   @bug: the closing memset wipes the local pointer c (sizeof(c)), not the context. SSLeay does the same.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in obj_001530E0.gcc_7.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB6CD0.c func_00BB6CD0
void MD2_Final(unsigned char *md, MD2_CTX *c) {
    int i;
    int v;
    register unsigned char *cp;
    register unsigned int *p1;
    register unsigned int *p2;
    cp = c->data;
    p1 = c->state;
    p2 = c->cksm;
    /* Fill the last block out to 16 bytes, each filling byte holding how many there are, and stir it in. */
    v = 16 - c->num;
    for (i = c->num; i < 16; i++) {
        cp[i] = (unsigned char)v;
    }

    md2_block(c, cp);
    /* Then stir in the 16-byte check block built up along the way. */
    for (i = 0; i < 16; i++) {
        cp[i] = (unsigned char)p2[i];
    }

    md2_block(c, cp);
    /* The fingerprint is the 16 numbers of the running state, one byte each. */
    for (i = 0; i < 16; i++) {
        md[i] = (unsigned char)(p1[i] & 0xff);
    }

    /* Meant to wipe the record; see the bug in the opening. */
    memset((char *)(&c), 0, sizeof(c));
}
