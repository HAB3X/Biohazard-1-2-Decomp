// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB3090.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
      src/overlays/https/func_00BB3090.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern unsigned char D_00716980[128];

/* Turns a block of base-64 text back into bytes, four characters to three bytes. Out: the number of bytes, or -1 on
   bad text.
   @bug: the leading blanks are skipped with the byte read before n is tested, so n <= 0 still reads f[0].
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by EVP_DecodeUpdate and EVP_DecodeFinal.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB3090.c func_00BB3090
int EVP_DecodeBlock(unsigned char *t, unsigned char *f, int n) {
    int i;
    int ret = 0;
    int a;
    int b;
    int c;
    int d;
    unsigned long l;
    /* D_00716980 sorts each character: its 6-bit value, 0xE0 for a space, or a mark (0x80 and up) for anything else.
       Skip spaces at the start, then drop spaces, line ends and the like at the end. */
    while ((D_00716980[(*f) & 0x7f] == 0xE0) && (n > 0)) {
        f++;
        n--;
    }

    while ((n > 3) && ((D_00716980[f[n - 1] & 0x7f] | 0x13) == 0xF3)) {
        n--;
    }

    /* The text must come in whole groups of four characters. */
    if ((n % 4) != 0) {
        return -1;
    }
    /* Each group of four characters (6 bits each) makes three bytes; a character that is not base-64 makes it bad text
       (-1). */
    for (i = 0; i < n; i += 4) {
        a = D_00716980[(*(f++)) & 0x7f];
        b = D_00716980[(*(f++)) & 0x7f];
        c = D_00716980[(*(f++)) & 0x7f];
        d = D_00716980[(*(f++)) & 0x7f];
        if ((((a & 0x80) || (b & 0x80)) || (c & 0x80)) || (d & 0x80)) {
            return -1;
        }
        l = (((((unsigned long)a) << 18L) | (((unsigned long)b) << 12L)) | (((unsigned long)c) << 6L)) |
            ((unsigned long)d);
        *(t++) = ((unsigned char)(l >> 16L)) & 0xff;
        *(t++) = ((unsigned char)(l >> 8L)) & 0xff;
        *(t++) = ((unsigned char)l) & 0xff;
        ret += 3;
    }

    return ret;
}
