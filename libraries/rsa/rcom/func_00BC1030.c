// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC1030.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A random-byte maker is a record of
   routines and their state that make random bytes, for keys and secure connections.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/byte_source.h"

/* Asks a random-byte maker how much truly unpredictable seed data (entropy) it has taken in so far, through its control
   routine (request 3), into the caller's place; 0 when it has no control routine. Out: what the control routine gives
   back, or 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC1030.c func_00BC1030
s32 R_rand_entropy_count(HttpsByteSource *source, s64 *out) {
    s64 value;
    s32 result = 0;

    if (!source || !source->control) {
        value = 0;
    } else {
        result = source->control(source, 3, &value);
    }
    if (out) {
        *out = value;
    }
    return result;
}
