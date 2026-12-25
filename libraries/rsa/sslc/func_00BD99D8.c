// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD99D8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD99D8.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* SSLeay's stack, with its data as the address the copies take */
typedef struct {
    /* 0x00 */ s32 num;
    /* 0x04 */ s32 data;
    /* 0x08 */ s32 sorted;
    /* 0x0C */ s32 num_alloc;
    /* 0x10 */ s32 comp;
} StackWords;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memcpy_call(s32, s32, s32) __asm__("memcpy");

s32 R_realloc(s32, s32, M2C_UNK);

void *sk_new(s32);

/* Makes a copy of a list (the list itself; the entries are shared). Out: the copy, or nothing when memory runs out.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by X509_verify_cert.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD99D8.c func_00BD99D8
void *sk_dup(void *stack) {
    s32 data;
    void *copy;

    copy = sk_new(((StackWords *)stack)->comp);
    if (copy != NULL) {
        data = R_realloc(((StackWords *)copy)->data, ((StackWords *)stack)->num_alloc * 4, 0);
        if (data != 0) {
            ((StackWords *)copy)->data = data;
            ((StackWords *)copy)->num = (s32)((StackWords *)stack)->num;
            memcpy_call(data, ((StackWords *)stack)->data, ((StackWords *)stack)->num * 4);
            ((StackWords *)copy)->sorted = (s32)((StackWords *)stack)->sorted;
            ((StackWords *)copy)->num_alloc = (s32)((StackWords *)stack)->num_alloc;
            ((StackWords *)copy)->comp = (s32)((StackWords *)stack)->comp;
            return copy;
        }
    }
    return NULL;
}
