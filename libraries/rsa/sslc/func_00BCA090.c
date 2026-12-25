// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCA090.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl2_get_cipher: entry u of the SSL 2 cipher table (8 entries of 0x28 bytes, stored in reverse order), or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA090.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); cipher: one
   way of scrambling data with a key (DES, RC2 and RC4 are three); SSL, TLS, handshake: the agreed way two computers set
   up a scrambled link; the opening exchange of keys and certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its
   versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

typedef struct {
    int valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
    unsigned long mask;
} SslCipherEntry;

SslCipherEntry D_00718A20[8] = {
    { 1, "EXP-RC4-MD5", 0x2020080UL, 0x00521021UL, 0x205UL, 0x0037FFFFUL },
    { 1, "RC4-MD5", 0x2010080UL, 0x02621021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-RC2-CBC-MD5", 0x2040080UL, 0x00522021UL, 0x205UL, 0x0037FFFFUL },
    { 1, "RC2-CBC-MD5", 0x2030080UL, 0x02622021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "IDEA-CBC-MD5", 0x2050080UL, 0x02624021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "DES-CBC-MD5", 0x2060040UL, 0x01620421UL, 0x0UL, 0x0037FFFFUL },
    { 1, "DES-CBC3-MD5", 0x20700C0UL, 0x04620821UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-RC4-64-MD5", 0x2080080UL, 0x01521021UL, 0x408UL, 0x0037FFFFUL },
};

/* Gives one of SSL 2's 8 cipher choices by its place.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl23_get_cipher.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCA090.c func_00BCA090
void *ssl2_get_cipher(u32 index) {
    if (index < 8U) {
        return ((7 - index) * 0x28) + ((void *)D_00718A20);
    }
    return NULL;
}
