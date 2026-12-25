// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BBA190.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA190.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);

extern s32 OP_default_callback(void *, void *, u64 *, s32, void *, s32);

extern void OP_CTX_set_function(void *, OperationCallback);

extern s32 OP_CTX_code(void *, void *), OP_CTX_run(void *, void *), OP_CTX_encode(void *, void *, s32 *, s32);

/* Writes a packed value (such as a key) in one call by running a writing script. Uses the caller's script-runner record
   (emptied first), or a 240-byte one of its own; loads the caller's step settings when given, runs the script (which
   builds the tree of packed values from a list of named values), then writes the tree out as bytes. Its own record is
   freed at the end. Out: 0 when it worked, else the error number of the step that failed.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA190.c func_00BBA190
s32 OP_encode(u8 *supplied, void *options, void *operation, void *buffer, s32 *length, s32 mode) {
    int result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        OP_CTX_init(local);
        OP_CTX_set_function(local, OP_default_callback);
        context = local;
    } else {
        OP_CTX_reset(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = OP_CTX_code(context, options), result == 0))) &&
        ((result = OP_CTX_run(context, operation), result == 0))) {
        result = OP_CTX_encode(context, buffer, length, mode);
    }
    if (supplied == 0) {
        OP_CTX_free(local);
    }
    return result;
}
