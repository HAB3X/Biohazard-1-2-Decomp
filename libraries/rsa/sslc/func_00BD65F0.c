// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD65F0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SHA1_Final: pads the message, appends its bit length and writes the 20-byte digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD65F0.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct SHAstate_st {
    unsigned long h0;
    unsigned long h1;
    unsigned long h2;
    unsigned long h3;
    unsigned long h4;
    unsigned long Nl;
    unsigned long Nh;
    unsigned long data[16];
    int num;
    void (*block)(struct SHAstate_st *, unsigned long *, int);
} SHA_CTX;

/* Finishes a SHA-1 sum: adds the closing filling and the length, writes the 20-byte fingerprint and sets the
   count of waiting bytes back to 0 (nothing is wiped).
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in obj_001530E0.gcc_10.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD65F0.c func_00BD65F0
void SHA1_Final(unsigned char *md, SHA_CTX *c) {
    register int i;
    register int j;
    register unsigned long l;
    register unsigned long *p;
    extern unsigned char D_00719348[4];
    unsigned char *cp = D_00719348;
    /* The last part block is kept as 16 32-bit words, num bytes of it used. Add the end marker after the data: the 4
       bytes D_00719348 (0x80 then zeros) fill out the current word from where the data stops (each case runs on into
       the next). */
    p = c->data;
    j = c->num;
    i = j >> 2;
    l = p[i];
    {
        switch (j & 0x03) {
        case 0:
            l = ((unsigned long)(*(cp++))) << 24;

        case 1:
            l |= ((unsigned long)(*(cp++))) << 16;

        case 2:
            l |= ((unsigned long)(*(cp++))) << 8;

        case 3:
            l |= (unsigned long)(*(cp++));
        }
    }

    p[i] = l;
    i++;
    /* No room left for the 8-byte length: fill the block with zeros, stir it in, and start an empty one. */
    if (c->num >= 56) {
        for (; i < 16; i++) {
            p[i] = 0;
        }

        c->block(c, p, 64);
        i = 0;
    }
    /* Zeros up to the last two words, which take the length of the data in bits (Nh high, Nl low); stir in the
       block. */
    for (; i < (16 - 2); i++) {
        p[i] = 0;
    }

    p[16 - 2] = c->Nh;
    p[16 - 1] = c->Nl;
    c->block(c, p, 64);
    /* Write the five 32-bit state words, high byte first: the 20-byte fingerprint. */
    cp = md;
    l = c->h0;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h1;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h2;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h3;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h4;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    /* Set the part-block count back to 0; nothing else in the record is wiped. */
    c->num = 0;
}
