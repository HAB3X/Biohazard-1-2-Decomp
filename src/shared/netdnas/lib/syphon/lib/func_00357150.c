// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define sceInsock_bswap32 func_006C7B20

/* htonl-style byte swap (libinsck). The do-while(0) keeps the first shift ahead of the masked term (loop notes block scheduling). */
// src: SYPHON src/lib/func_00357150.c sceInsock_bswap32
unsigned int sceInsock_bswap32(unsigned int x) {
    unsigned int r, t;
    do { r = x << 24; } while (0);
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
