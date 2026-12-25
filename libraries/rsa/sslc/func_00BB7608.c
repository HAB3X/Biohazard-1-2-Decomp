// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7608.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   MD5: one-shot MD5, into md or a static buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7608.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern unsigned char D_00720710[16];

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct MD5state_st {
    unsigned int A;
    unsigned int B;
    unsigned int C;
    unsigned int D;
    unsigned int Nl;
    unsigned int Nh;
    unsigned int data[16];
    int num;
} MD5_CTX;

extern void MD5_Init(MD5_CTX *c);

extern void MD5_Update(MD5_CTX *c, unsigned char *data, unsigned int len);

extern void MD5_Final(unsigned char *md, MD5_CTX *c);

/* Works out the MD5 fingerprint of a block of data in one call. Out: where the 16 bytes were put.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by X509_NAME_hash.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7608.c func_00BB7608
unsigned char *MD5(unsigned char *d, unsigned int n, unsigned char *md) {
    MD5_CTX c;
    if (md == 0) {
        md = D_00720710;
    }
    MD5_Init(&c);
    MD5_Update(&c, d, n);
    MD5_Final(md, &c);
    memset(&c, 0, sizeof(c));
    return md;
}
