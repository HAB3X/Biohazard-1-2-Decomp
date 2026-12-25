// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD1C8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_library_evp_setup: registers the ciphers and digests SSL uses, with their SSL 2 and SSL 3 aliases, and enables
   DSA, DH and RSA.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD1C8.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); cipher: one
   way of scrambling data with a key (DES, RC2 and RC4 are three); RSA, DSA, DH: key-pair methods; RSA and DSA sign and
   lock data with a public and a secret key, DH lets two sides agree a shared key over an open line; SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern s32 SSL_enable_DH(void);

extern void SSL_enable_DSA(void);

extern s32 *EVP_des_ede3_cbc(void);

extern s32 *EVP_des_cbc(void);

extern s32 *EVP_rc2_cbc(void);

extern s32 *EVP_rc4(void);

M2C_UNK EVP_OBJ_add_cipher(s32);

M2C_UNK EVP_OBJ_add_digest(s32);

M2C_UNK EVP_OBJ_add_digest_alias(M2C_UNK *, M2C_UNK *);

extern s32 *EVP_dss1(void);

extern s32 *EVP_md2(void);

extern s32 *EVP_md5(void);

extern s32 *EVP_sha1(void);

extern void SSL_enable_RSA(void);

M2C_UNK SSL_feature_set(M2C_UNK);

extern char D_0071DEE0[];

extern char D_0071DEE8[];

extern char D_0071DEF8[];

extern char D_0071DF08[];

extern char D_0071DF10[];

/* Registers the scrambling and fingerprint methods secure connections use (DES, triple DES, RC4, RC2, MD5, SHA-1 and
   so on) and their nicknames. Out: 1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by SSL_library_init.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD1C8.c func_00BCD1C8
s32 SSL_library_evp_setup(void) {
    EVP_OBJ_add_cipher(EVP_des_cbc());
    EVP_OBJ_add_cipher(EVP_des_ede3_cbc());
    EVP_OBJ_add_cipher(EVP_rc4());
    EVP_OBJ_add_cipher(EVP_rc2_cbc());
    EVP_OBJ_add_digest(EVP_md2());
    EVP_OBJ_add_digest(EVP_md5());
    EVP_OBJ_add_digest_alias(((void *)D_0071DEE0 /* "MD5" */), ((void *)D_0071DEE8 /* "ssl2-md5" */));
    EVP_OBJ_add_digest_alias(((void *)D_0071DEE0 /* "MD5" */), ((void *)D_0071DEF8 /* "ssl3-md5" */));
    EVP_OBJ_add_digest(EVP_sha1());
    EVP_OBJ_add_digest_alias(((void *)D_0071DF08 /* "SHA1" */), ((void *)D_0071DF10 /* "ssl3-sha1" */));
    EVP_OBJ_add_digest(EVP_dss1());
    SSL_enable_DSA();
    SSL_feature_set(2);
    SSL_enable_DH();
    SSL_feature_set(1);
    SSL_enable_RSA();
    return 1;
}
