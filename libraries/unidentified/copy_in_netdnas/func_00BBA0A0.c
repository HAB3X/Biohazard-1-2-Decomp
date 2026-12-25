// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > unidentified > copy in netdnas > func_00BBA0A0.c */
/* netdnas: one-shot use of a processing context: prepares the caller's context, or a temporary 240-byte one on the
   stack, applies the options, feeds it the buffer (func_006E91E8) and then runs the operation (func_006E9F40). The
   first failing step's result is returned. Part of the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA0A0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E91E8 func_006D8920
#define D_006E8B78 func_006D82B0
#define func_006E8DC8 func_006D8500
#define func_006E8DD8 func_006D8510
#define func_006E9088 func_006D87C0
#define func_006E9110 func_006D8848
#define func_006E9F40 func_006D9678
#define func_006E8D98 func_006D84D0
#endif
#include "ssl/netdnas_sslc.h"

extern s32 D_006E8B78(void *, void *, u64 *, s32, void *, s32); /* the callback a temporary context is given */
extern void func_006E8D98(void *context);
extern void func_006E8DC8(void *context, OperationCallback callback);
extern s32 func_006E8DD8(void *context, void *options);
extern void func_006E9088(void *context);
extern void func_006E9110(void *context);
extern s32 func_006E91E8(void *context, void *buffer, s32 length, s32 mode);
extern s32 func_006E9F40(void *context, void *operation);

/* Runs one whole encryption-library operation in a single call (a "context" is the working record such an operation
   keeps its state in; a temporary one is made in this function's own memory, its "stack", and thrown away after). It
   belongs to the encryption library (SSL: the code that keeps an internet connection private) that the online disc
   check (DNAS, Sony's check that the disc is genuine before the game goes online) uses to talk to Sony's servers. Its
   own name and its helpers' names are still their places in memory: the library's names are not known. In:
   `supplied`, a working record to use (0 to use a temporary one); `options`, settings to apply (0 for none);
   `operation`, the operation; `buffer`, `length`, the data; `mode`, passed on to the feeding step (what it switches is
   not known yet). Out: 0, or the first step's error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA0A0.c func_00BBA0A0
s32 func_006EA090(u8 *supplied, void *options, void *operation, void *buffer, s32 length, s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    /* Step 1. Set up the working record: a temporary one here, or the caller's, reset. */
    if (supplied == 0) {
        func_006E8D98(local);
        func_006E8DC8(local, D_006E8B78);
        context = local;
    } else {
        func_006E9110(supplied);
        context = supplied;
    }
    /* Step 2. Apply the options, feed in the data, then run the operation. Each step runs only if the one before
       worked. */
    if (((options == 0) || ((result = func_006E8DD8(context, options)) == 0)) &&
        ((result = func_006E91E8(context, buffer, length, mode)) == 0)) {
        result = func_006E9F40(context, operation);
    }
    /* Step 3. Clean up the temporary record. */
    if (supplied == 0) {
        func_006E9088(local);
    }
    return result;
}
