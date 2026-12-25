// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > bn_num_bits_word.c */
/* NETHTTP.BIN: RCOM's bignum library: the number of bits of a word, from a table of the bits of a nibble.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The table: how many bits each number 0 to 15 uses; the address name is all the tree has. */
extern const char D_0071B438[];

/* Counts the bits a 64-bit number really uses, by a 16-entry table on its top non-zero part. BN_num_bits uses it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int BN_num_bits_word(unsigned long l) {
    int shift;

    if (l & 0xffffffff00000000UL) {
        if (l & 0xffff000000000000UL) {
            shift = (l & 0xff00000000000000UL) ? 56 : 48;
        } else {
            shift = (l & 0x0000ff0000000000UL) ? 40 : 32;
        }
    } else {
        if (l & 0x00000000ffff0000UL) {
            shift = (l & 0x00000000ff000000UL) ? 24 : 16;
        } else {
            shift = (l & 0x000000000000ff00UL) ? 8 : 0;
        }
    }
    l >>= shift;
    if (l & 0xf0) {
        return D_0071B438[(int)(l >> 4)] + shift + 4;
    }
    return D_0071B438[(int)l] + shift;
}
