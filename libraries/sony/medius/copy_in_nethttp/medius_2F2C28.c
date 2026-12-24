// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > medius > copy in nethttp > medius_2F2C28.c */
/* NETHTTP.BIN: library code: md5Init.
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/medius/medius_2F2C28.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "libgcc/types_7.h"

typedef struct {
    unsigned int state[4];
    unsigned int count[2];
    unsigned char buffer[64];
} MD5_CTX;

/* Starts an MD5 checksum: sets the four starting values the method lays down and the count of data to zero. (MD5 turns
   any amount of data into a 16-byte fingerprint; the online code uses it to check data and prove passwords.) In:
   `context`, the checksum's working record.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_2F2C28.c md5Init
void md5Init(MD5_CTX *context) {
    context->count[0] = context->count[1] = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
}
