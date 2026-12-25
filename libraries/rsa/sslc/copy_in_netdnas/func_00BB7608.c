// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB7608.c */
/* netdnas: the one-call MD5 of a buffer; writes the digest to md, or to a static buffer when md is null, and clears the
   working state. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7608.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E6DB0 func_006D64E8
#define func_006E6E00 func_006D6538
#define func_006E7340 f2_func_006D6A78
#define D_007EB018 f2_D_007C0E18
#endif


/* the layout this binary uses: 32-bit words, where the SSLeay 0.9.1b header's MD5_CTX has long ones */
typedef struct MD5state_st {
    unsigned int A; /* 0x00 */
    unsigned int B; /* 0x04 */
    unsigned int C; /* 0x08 */
    unsigned int D; /* 0x0C */
    unsigned int Nl; /* 0x10 */
    unsigned int Nh; /* 0x14 */
    unsigned int data[16]; /* 0x18 */
    int num; /* 0x58 */
} MD5_CTX; /* 0x5C */

typedef unsigned int size_t;

extern unsigned char D_007EB018[16]; /* the static digest */
extern void func_006E6DB0(MD5_CTX *c); /* likely MD5_Init */
extern void func_006E6E00(MD5_CTX *c, unsigned char *data, unsigned int len); /* likely MD5_Update */
extern void func_006E7340(unsigned char *md, MD5_CTX *c); /* likely MD5_Final */
extern void *memset(void *to, int value, size_t length);

/* Likely library name: MD5 (SSLeay's md5_one.c function does the same three steps into a shared memory area). */
/* Works out the MD5 fingerprint of a run of data in one call: starts a sum, feeds in the data, finishes, then wipes
   the working record. Out: where the 16-byte fingerprint was put (the library's own shared area when none is given).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7608.c func_00BB7608
unsigned char *func_006E75F8(unsigned char *d, unsigned int n, unsigned char *md) {
    MD5_CTX c;
    if (md == 0) {
        md = D_007EB018;
    }
    func_006E6DB0(&c);
    func_006E6E00(&c, d, n);
    func_006E7340(md, &c);
    memset(&c, 0, sizeof(c));
    return md;
}
