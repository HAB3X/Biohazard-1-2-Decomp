// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD7300.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   load_ciphers: finds the scrambling and fingerprint methods by name, once.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7300.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

s32 EVP_OBJ_get_cipherbyname(M2C_UNK *);

s32 EVP_OBJ_get_digestbyname(M2C_UNK *);

extern char ssl_cipher_methods[];

extern char ssl_digest_methods[];

extern s32 init_ciphers;

extern char D_0071F348[];

extern char D_0071F350[];

extern char D_0071F378[];

extern char D_0071F400[];

extern char D_0071F408[];

extern char D_0071F418[];

extern char D_0071F420[];

/* Looks up, once, the scrambling and fingerprint methods the cipher choices use, by name, and keeps them in two
   tables.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD7300.c func_00BD7300
void load_ciphers(void) {
    /* Mark the tables as filled, then look each method up by its short name. The places follow ssl_cipher_get_evp's
       order: scrambling methods 0 DES, 1 triple DES, 2 RC4, 3 RC2, 4 IDEA; fingerprint methods 0 MD5, 1 SHA-1. */
    init_ciphers = 0;
    ((s32 *)ssl_cipher_methods)[0] = EVP_OBJ_get_cipherbyname(((void *)D_0071F400));
    ((s32 *)ssl_cipher_methods)[1] = EVP_OBJ_get_cipherbyname(((void *)D_0071F408));
    ((s32 *)ssl_cipher_methods)[2] = EVP_OBJ_get_cipherbyname(((void *)D_0071F378));
    ((s32 *)ssl_cipher_methods)[3] = EVP_OBJ_get_cipherbyname(((void *)D_0071F418));
    ((s32 *)ssl_cipher_methods)[4] = EVP_OBJ_get_cipherbyname(((void *)D_0071F420));
    ((s32 *)ssl_digest_methods)[0] = EVP_OBJ_get_digestbyname(((void *)D_0071F350));
    ((s32 *)ssl_digest_methods)[1] = EVP_OBJ_get_digestbyname(((void *)D_0071F348));
}
