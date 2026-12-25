// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > unidentified > copy in netdnas > func_00357150.c */
/* netdnas: swaps the byte order of a 32-bit word.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#ifdef NON_MATCHING /* func_006C7B20: two instructions swap: this compiler schedules the masked term before the first
   shift. A do while (0) round the first shift gives the game's order, but nothing shows the original had one (the trick
   came with the Syphon Filter donor).
   In plain words: this draft comes out with two steps in the other order, so the game's own compiled copy is used. */
/* Turns a number's four bytes (a 32-bit number) end for end. The online disc check (DNAS) uses it for numbers it
   sends and receives. Networks send numbers highest byte first and this console stores
   them lowest byte first, so numbers are turned on the way in and out. In: `x`. Out: the turned number.
   Its own name is still its place in memory. It may be Sony's sceInsockHtonl ("host to network, long") or its twin
   sceInsockNtohl: both turn the bytes the same way, so nothing here tells them apart.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_00357150.c sceInsock_bswap32
unsigned int func_006C7B20(unsigned int x) {
    unsigned int r, t;

    /* Byte 0 goes to the top, byte 1 to byte 2, byte 2 to byte 1, and the top byte to the bottom. */
    r = x << 24;
    t = x & 0xFF00;
    t <<= 8;
    r |= t;
    t = x >> 8;
    t &= 0xFF00;
    r |= t;
    t = x >> 24;
    r |= t;
    return r;
}
#endif
