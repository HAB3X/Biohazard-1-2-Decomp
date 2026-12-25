// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0EA0.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A random-byte maker is a record of
   routines and their state that make random bytes, for keys and secure connections.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BC1088 R_rand_get_default
#include "http/byte_source.h"

extern void *R_malloc(u32 size);

extern void R_free(void *block);

extern void *memset(void *dest, int value, u32 size);

/* Makes a new random-byte maker of the same kind as a given one (or as the library's usual one, when none is given):
   copies its routines, marks the copy as made by the library, and asks the maker's control routine to fill in the
   copy's state. Out: the new maker, or 0 when memory runs out or the control routine fails.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0EA0.c func_00BC0EA0
HttpsByteSource *R_rand_new(HttpsByteSource *source) {
    HttpsByteSource *copy;

    if (!source) {
        return R_rand_new(R_rand_get_default());
    }
    copy = R_malloc(sizeof(*copy));
    if (!copy) {
        return 0;
    }
    memset(copy, 0, sizeof(*copy));
    copy->flags |= 1;
    *copy = *source;
    copy->state = 0;
    copy->flags |= 1;
    if (source->control && source->control(source, 1, copy)) {
        R_free(copy);
        copy = 0;
    }
    return copy;
}
