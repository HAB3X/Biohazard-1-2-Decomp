// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB2CE8.c */
/* netdnas: base64-encodes a block, four characters for every three bytes with '=' padding, and ends it with a zero.
   Returns the number of characters. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2CE8.c.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00756010 f2_D_00741E10
#endif


/* The alphabet, D_00756010: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/" */
extern unsigned char D_00756010[65];

/* Turns bytes into base-64 text (the 64-character alphabet used to carry bytes as text), three bytes to four
   characters, with "=" filling at the end. Out: the number of characters. SSL-C's EVP_EncodeBlock: the disc check's
   list of names it shares with the secure web program (netdnas.lib.txt) gives EVP_EncodeBlock this address. That list
   already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB2CE8.c func_00BB2CE8
int func_006E31B0(unsigned char *t, unsigned char *f, int dlen) {
    int i;
    int ret = 0;
    unsigned long l;
    for (i = dlen; i > 0; i -= 3) {
        if (i >= 3) {
            l = ((((unsigned long)f[0]) << 16L) | (((unsigned long)f[1]) << 8L)) | f[2];
            *(t++) = D_00756010[(l >> 18L) & 0x3f];
            *(t++) = D_00756010[(l >> 12L) & 0x3f];
            *(t++) = D_00756010[(l >> 6L) & 0x3f];
            *(t++) = D_00756010[l & 0x3f];
        } else {
            l = ((unsigned long)f[0]) << 16L;
            if (i == 2) {
                l |= ((unsigned long)f[1]) << 8L;
            }
            *(t++) = D_00756010[(l >> 18L) & 0x3f];
            *(t++) = D_00756010[(l >> 12L) & 0x3f];
            *(t++) = (i == 1) ? ('=') : (D_00756010[(l >> 6L) & 0x3f]);
            *(t++) = '=';
        }
        ret += 4;
        f += 3;
    }

    *t = '\0';
    return ret;
}
