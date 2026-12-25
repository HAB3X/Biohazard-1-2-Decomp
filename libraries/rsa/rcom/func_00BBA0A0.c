// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BBA0A0.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA0A0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);

extern s32 OP_default_callback(void *, void *, u64 *, s32, void *, s32);

extern void OP_CTX_init_read(void *), OP_CTX_reset(void *), OP_CTX_free(void *);

extern void OP_CTX_set_function(void *, OperationCallback);

extern s32 OP_CTX_code(void *, void *), OP_CTX_run(void *, void *), OP_CTX_decode(void *, void *, s32, s32);

/* Reads a packed value (such as a key) in one call by running a reading script over it. Uses the caller's script-runner
   record (emptied first), or a 240-byte one of its own for this call; loads the caller's step settings when given,
   reads the packed bytes in, then runs the script, which pulls the wanted numbers out into a list of named values. Its
   own record is freed at the end. Out: 0 when it worked, else the error number of the step that failed.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA0A0.c func_00BBA0A0
s32 OP_decode(u8 *supplied, void *options, void *operation, void *buffer, s32 length, s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        OP_CTX_init_read(local);
        OP_CTX_set_function(local, OP_default_callback);
        context = local;
    } else {
        OP_CTX_reset(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = OP_CTX_code(context, options), result == 0))) &&
        ((result = OP_CTX_decode(context, buffer, length, mode), result == 0))) {
        result = OP_CTX_run(context, operation);
    }
    if (supplied == 0) {
        OP_CTX_free(local);
    }
    return result;
}
