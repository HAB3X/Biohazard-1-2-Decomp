// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCC150.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_get_cipher: entry u of the SSL 3 cipher table (35 entries of 0x28 bytes, stored in reverse order), or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC150.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); cipher: one
   way of scrambling data with a key (DES, RC2 and RC4 are three); RSA, DSA, DH: key-pair methods; RSA and DSA sign and
   lock data with a public and a secret key, DH lets two sides agree a shared key over an open line; SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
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

SslCipherEntry D_00718C38[35] = {
    { 1, "NULL-MD5", 0x3000001UL, 0x00A30021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "NULL-SHA", 0x3000002UL, 0x00A50021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-ADH-RC4-MD5", 0x3000017UL, 0x00921110UL, 0x205UL, 0x0037FFFFUL },
    { 1, "ADH-RC4-MD5", 0x3000018UL, 0x00A21110UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-ADH-DES-CBC-SHA", 0x3000019UL, 0x00940510UL, 0x205UL, 0x0037FFFFUL },
    { 1, "ADH-DES-CBC-SHA", 0x300001AUL, 0x00A40510UL, 0x0UL, 0x0037FFFFUL },
    { 1, "ADH-DES-CBC3-SHA", 0x300001BUL, 0x00A40910UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-RC4-MD5", 0x3000003UL, 0x00921021UL, 0x205UL, 0x0037FFFFUL },
    { 1, "RC4-MD5", 0x3000004UL, 0x02A21021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "RC4-SHA", 0x3000005UL, 0x02A41021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-RC2-CBC-MD5", 0x3000006UL, 0x00922021UL, 0x205UL, 0x0037FFFFUL },
    { 1, "IDEA-CBC-SHA", 0x3000007UL, 0x02A44021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-DES-CBC-SHA", 0x3000008UL, 0x00940421UL, 0x205UL, 0x0037FFFFUL },
    { 1, "DES-CBC-SHA", 0x3000009UL, 0x01A40421UL, 0x0UL, 0x0037FFFFUL },
    { 1, "DES-CBC3-SHA", 0x300000AUL, 0x04A40821UL, 0x0UL, 0x0037FFFFUL },
    { 0, "EXP-DH-DSS-DES-CBC-SHA", 0x300000BUL, 0x00940604UL, 0x205UL, 0x0037FFFFUL },
    { 0, "DH-DSS-DES-CBC-SHA", 0x300000CUL, 0x01A40604UL, 0x0UL, 0x0037FFFFUL },
    { 0, "DH-DSS-DES-CBC3-SHA", 0x300000DUL, 0x04A40A04UL, 0x0UL, 0x0037FFFFUL },
    { 0, "EXP-DH-RSA-DES-CBC-SHA", 0x300000EUL, 0x00940602UL, 0x205UL, 0x0037FFFFUL },
    { 0, "DH-RSA-DES-CBC-SHA", 0x300000FUL, 0x01A40602UL, 0x0UL, 0x0037FFFFUL },
    { 0, "DH-RSA-DES-CBC3-SHA", 0x3000010UL, 0x04A40A02UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-EDH-DSS-DES-CBC-SHA", 0x3000011UL, 0x00940450UL, 0x205UL, 0x0037FFFFUL },
    { 1, "EDH-DSS-DES-CBC-SHA", 0x3000012UL, 0x01A40450UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EDH-DSS-DES-CBC3-SHA", 0x3000013UL, 0x04A40850UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-EDH-RSA-DES-CBC-SHA", 0x3000014UL, 0x00940430UL, 0x205UL, 0x0037FFFFUL },
    { 1, "EDH-RSA-DES-CBC-SHA", 0x3000015UL, 0x01A40430UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EDH-RSA-DES-CBC3-SHA", 0x3000016UL, 0x04A40830UL, 0x0UL, 0x0037FFFFUL },
    { 0, "FZA-NULL-SHA", 0x300001CUL, 0x00A50088UL, 0x0UL, 0x0037FFFFUL },
    { 0, "FZA-FZA-CBC-SHA", 0x300001DUL, 0x00A48088UL, 0x0UL, 0x0037FFFFUL },
    { 0, "FZA-RC4-SHA", 0x300001EUL, 0x00A41088UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-RC4-56-SHA", 0x3000064UL, 0x00941021UL, 0x407UL, 0x0037FFFFUL },
    { 1, "EXP-DES-56-SHA", 0x3000062UL, 0x00940421UL, 0x408UL, 0x0037FFFFUL },
    { 1, "EDH-DSS-RC4-SHA", 0x3000066UL, 0x00841050UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-EDH-DSS-RC4-56-SHA", 0x3000065UL, 0x00941050UL, 0x407UL, 0x0037FFFFUL },
    { 1, "EXP-EDH-DSS-DES-56-SHA", 0x3000063UL, 0x00940450UL, 0x408UL, 0x0037FFFFUL },
};

/* Gives one of SSL 3's 35 cipher choices by its place.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl23_get_cipher.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC150.c func_00BCC150
void *ssl3_get_cipher(u32 index) {
    if (index < 0x23U) {
        return ((0x22 - index) * 0x28) + ((void *)D_00718C38);
    }
    return NULL;
}
