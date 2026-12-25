// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA6A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_append: appends a block to a buffer and returns the new length.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA6A8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"
#include "http/ssleay_091b_types.h"

extern s32 BUF_MEM_grow(BUF_MEM *buffer, s32 length);

extern void *memcpy(void *, const void *, u32);

/* Adds `size` bytes to the end of a growing memory area. Out: the new length, or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA6A8.c func_00BAA6A8
s32 BUF_MEM_append(BUF_MEM *buffer, const void *data, u32 size) {
    s32 previous = buffer->length;
    s32 requested = previous + size;
    s32 result = BUF_MEM_grow(buffer, requested);
    if (result == requested) {
        memcpy(buffer->data + previous, data, size);
    }
    return result;
}
