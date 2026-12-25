// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB69A8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   MD2_Update: hashes bytes, keeping a partial 16-byte block.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB69A8.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern void md2_block(MD2_CTX *c, unsigned char *d);

/* Feeds more data into an MD2 sum, working through whole 16-byte blocks and keeping the rest.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in obj_001530E0.gcc_7.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB69A8.c func_00BB69A8
void MD2_Update(MD2_CTX *c, register unsigned char *data, unsigned long len) {
    register unsigned char *p;
    if (len == 0) {
        return;
    }
    /* The record holds a part block of up to 16 bytes from the last call (num bytes). Top it up first: when the new
       data fills it, stir the full block in; otherwise just add the data and stop. */
    p = c->data;
    if (c->num != 0) {
        if ((c->num + len) >= 16) {
            memcpy(&p[c->num], data, 16 - c->num);
            md2_block(c, c->data);
            data += 16 - c->num;
            len -= 16 - c->num;
            c->num = 0;
        } else {
            memcpy(&p[c->num], data, (int)len);
            c->num += (int)len;
            return;
        }
    }
    /* Stir in every whole 16-byte block of the rest straight from the data. */
    while (len >= 16) {
        md2_block(c, data);
        data += 16;
        len -= 16;
    }

    /* Keep what is left (under 16 bytes) for the next call. */
    memcpy(p, data, (int)len);
    c->num = (int)len;
}
