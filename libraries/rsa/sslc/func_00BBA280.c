// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA280.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_PKEY_bits: the key size in bits: the RSA modulus or the DSA prime.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA280.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct bignum_st BIGNUM;

extern int BN_num_bits(BIGNUM *a);

typedef struct rsa_st RSA;

typedef struct dsa_st {
    unsigned char reserved_00[12];
    BIGNUM *p;
    unsigned char reserved_10[28];
} DSA;

typedef struct evp_pkey_st {
    int type;
    unsigned char reserved_04[8];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;

extern int RSA_size(RSA *);

/* Gives a key's strength in bits: the modulus for RSA, the number p for DSA; 0 for other kinds.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by SSL_EVP_PKEY_bits and
   X509_get_pubkey_bits.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA280.c func_00BBA280
int EVP_PKEY_bits(EVP_PKEY *pkey) {
    if (pkey->type == 6) {
        return RSA_size(pkey->pkey.rsa) * 8;
    } else if (pkey->type == 116) {
        return BN_num_bits(pkey->pkey.dsa->p);
    }
    return 0;
}
