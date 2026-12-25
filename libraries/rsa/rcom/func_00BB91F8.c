// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB91F8.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct {
    u8 reserved00[8];
    s32 value;
    u8 reserved0c[0xc4];
    s32 previous;
} BufferOperation;

extern s32 BER_parse(s32 *value, void *buffer, s32 length, s32 mode);

/* Reads packed bytes into a script-runner record's list of values. When the reading moved the list to new memory, it
   keeps a note of the old place. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB91F8.c func_00BB91F8
s32 OP_CTX_decode(BufferOperation *op, void *buffer, s32 length, s32 mode) {
    s32 before = op->value;
    s32 result = BER_parse(&op->value, buffer, length, mode);
    if (result == 0 && before != op->value) {
        op->previous = before;
    }
    return result;
}
