/* BOTH GAMES | engine > controllers and keyboard > pad_memory.c */
/* Wiping a block of memory for the controller code.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"

/* flpad_ram_clear: fills a block of memory with zeros, for the controller code: flPADWorkClear and ps2PADWorkClear use
   it to wipe the controllers' records when the controllers start or stop. In: dst, where the block starts; size, how
   many bytes. It clears four bytes at a time, then the one to three bytes left over.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018E430
void flpad_ram_clear(u32 *dst, s32 size) {
    s32 i;
    s32 rest = size & 3;
    u8 *b;

    /* Whole groups of four bytes first, then the bytes left over (rest: what is left after dividing by 4). */
    for (i = 0; i < size / 4; i++) {
        *dst++ = 0;
    }
    if (rest != 0) {
        b = (u8 *)dst;
        for (i = 0; i < rest; i++) {
            *b++ = 0;
        }
    }
}
