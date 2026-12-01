// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB0780.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAFBF0 des_encrypt2
#define func_00BB0780 des_decrypt3

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BAFBF0(unsigned long *data, des_key_schedule ks, int enc);


// src: PES6 src/overlays/https/func_00BB0780.c func_00BB0780
void func_00BB0780(unsigned long *data, des_key_schedule ks1, des_key_schedule ks2,
                   des_key_schedule ks3) {
    register unsigned long l;
    register unsigned long r;
    l = data[0];
    r = data[1];
    {
        register unsigned long tt;
        tt = ((r >> 4) ^ l) & 0x0f0f0f0fL, l ^= tt, r ^= tt << 4;
        tt = ((l >> 16) ^ r) & 0x0000ffffL, r ^= tt, l ^= tt << 16;
        tt = ((r >> 2) ^ l) & 0x33333333L, l ^= tt, r ^= tt << 2;
        tt = ((l >> 8) ^ r) & 0x00ff00ffL, r ^= tt, l ^= tt << 8;
        tt = ((r >> 1) ^ l) & 0x55555555L, l ^= tt, r ^= tt << 1;
    };
    data[0] = l;
    data[1] = r;
    func_00BAFBF0((unsigned long *)data, ks3, 0);
    func_00BAFBF0((unsigned long *)data, ks2, 1);
    func_00BAFBF0((unsigned long *)data, ks1, 0);
    l = data[0];
    r = data[1];
    {
        register unsigned long tt;
        tt = ((r >> 1) ^ l) & 0x55555555L, l ^= tt, r ^= tt << 1;
        tt = ((l >> 8) ^ r) & 0x00ff00ffL, r ^= tt, l ^= tt << 8;
        tt = ((r >> 2) ^ l) & 0x33333333L, l ^= tt, r ^= tt << 2;
        tt = ((l >> 16) ^ r) & 0x0000ffffL, r ^= tt, l ^= tt << 16;
        tt = ((r >> 4) ^ l) & 0x0f0f0f0fL, l ^= tt, r ^= tt << 4;
    };
    data[0] = l;
    data[1] = r;
}
