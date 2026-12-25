// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA6E0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_PKEY_type: the base type (RSA, DSA or DH) of a key type identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA6E0.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Reduces a key-kind number to its basic kind: 6 for RSA, 116 for DSA, 28 for Diffie-Hellman, 0 for unknown.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by d2i_PrivateKey, d2i_PublicKey and 2
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA6E0.c func_00BBA6E0
int EVP_PKEY_type(int type) {
    switch (type) {
    /* 6 and 19 are RSA kinds; 116, 67, 66, 113 and 70 are DSA kinds (signing methods that use a DSA key); 28 is
       Diffie-Hellman. */
    case 6:

    case 19:
        return 6;

    case 116:

    case 67:

    case 66:

    case 113:

    case 70:
        return 116;

    case 28:
        return 28;

    default:
        return 0;
    }
}
