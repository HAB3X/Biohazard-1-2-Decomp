// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA730.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BUF_MEM_consume.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA730.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* BUF_MEM, with its data as the address the copies take */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 data;
} BufMem;

/* match: the calls go through other names (such as memcpy_call) so the compiler cannot put its own built-in copies
   of those functions in their place, which would change the code. */
M2C_UNK memcpy_call(s32, s32, s32) __asm__("memcpy");

/* Takes `length` bytes off the front of a growing memory area (copying them to `out` when given) and moves the rest
   to the front. When fewer bytes are there, it takes them all. Out: `length`, the number asked for, even when fewer
   were there.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA730.c func_00BAA730
s32 BUF_MEM_consume(BufMem *buf, s32 out, s32 length) {
    s32 data;
    s32 available;

    available = buf->length;
    if (length < available) {
        if (out != 0) {
            memcpy_call(out, buf->data, length);
        }
        data = buf->data;
        memcpy_call(data, data + length, buf->length - length);
        buf->length = (s32)(buf->length - length);
    } else {
        if (out != 0) {
            memcpy_call(out, buf->data, available);
        }
        buf->length = 0;
    }
    return length;
}
