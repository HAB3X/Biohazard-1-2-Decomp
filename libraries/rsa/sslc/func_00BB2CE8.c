// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB2CE8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   EVP_EncodeBlock: base64 of a block, padded with '=' and ended with a zero; returns the character count.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2CE8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern unsigned char D_00716938[65];

/* Turns a block of bytes into base-64 text, three bytes to four characters, with "=" filling at the end. Out: the
   number of characters.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by EVP_EncodeFinal.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB2CE8.c func_00BB2CE8
int EVP_EncodeBlock(unsigned char *t, unsigned char *f, int dlen) {
    int i;
    int ret = 0;
    unsigned long l;
    /* Work through the bytes three at a time. D_00716938 is the table of the 64 base-64 characters; each character
       carries 6 of the 24 bits. */
    for (i = dlen; i > 0; i -= 3) {
        if (i >= 3) {
            l = ((((unsigned long)f[0]) << 16L) | (((unsigned long)f[1]) << 8L)) | f[2];
            *(t++) = D_00716938[(l >> 18L) & 0x3f];
            *(t++) = D_00716938[(l >> 12L) & 0x3f];
            *(t++) = D_00716938[(l >> 6L) & 0x3f];
            *(t++) = D_00716938[l & 0x3f];
        } else {
            /* One or two bytes left at the end: write what they make and fill the rest of the four characters with
               "=". */
            l = ((unsigned long)f[0]) << 16L;
            if (i == 2) {
                l |= ((unsigned long)f[1]) << 8L;
            }
            *(t++) = D_00716938[(l >> 18L) & 0x3f];
            *(t++) = D_00716938[(l >> 12L) & 0x3f];
            *(t++) = (i == 1) ? ('=') : (D_00716938[(l >> 6L) & 0x3f]);
            *(t++) = '=';
        }
        ret += 4;
        f += 3;
    }

    /* End the text with a zero byte; the count does not include it. */
    *t = '\0';
    return ret;
}
