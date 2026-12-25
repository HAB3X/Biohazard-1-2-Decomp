// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > copy in netdnas > func_00BBA190_f2.c */
/* netdnas (File 2): one-shot use of a processing context: prepares the caller's context, or a temporary 240-byte one on
   the stack, applies the options, runs the operation (func_006D9678) and then takes the result into the buffer
   (func_006D88A8). The same C as File 1's func_006EA180. Part of the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA190.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "ssl/netdnas_sslc.h"

extern s32 D_006D82B0(void *, void *, u64 *, s32, void *, s32); /* the callback a temporary context is given */
extern void func_006D84A0(void *context);
extern void func_006D8500(void *context, OperationCallback callback);
extern s32 func_006D8510(void *context, void *options);
extern void func_006D87C0(void *context);
extern void func_006D8848(void *context);
extern s32 func_006D88A8(void *context, void *buffer, s32 *length, s32 mode);
extern s32 func_006D9678(void *context, void *operation);

/* File 2's copy of File 1's func_006EA180 (the same C): runs one whole encryption-library operation in a single call
   and gives the result's length through `length`. A "context" is the working record such an operation keeps its state
   in; when the caller gives none, a temporary one is made in this function's own memory (its "stack") and thrown away
   after. It belongs to the encryption library (SSL: the code that keeps an internet connection private) that the online
   disc check (DNAS, Sony's check that the disc is genuine before the game goes online) uses to talk to Sony's servers.
   Its own name and its helpers' names are still their places in memory: the library's names are not known.
   In: `supplied`, a working record to use (0 for a temporary one); `options`, settings to apply (0 for none);
   `operation`, the operation; `buffer`, where the result goes; `length`, its length, given back; `mode`, passed on to
   the collecting step (what it switches is not known yet). Out: 0, or the first step's error.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BBA190.c func_00BBA190
s32 func_006D98B8(u8 *supplied, void *options, void *operation, void *buffer, s32 *length, s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    /* Step 1. Set up the working record: a temporary one here, or the caller's, reset. */
    if (supplied == 0) {
        func_006D84A0(local);
        func_006D8500(local, D_006D82B0);
        context = local;
    } else {
        func_006D8848(supplied);
        context = supplied;
    }
    /* Step 2. Apply the options, run the operation, then collect the result. */
    if (((options == 0) || ((result = func_006D8510(context, options)) == 0)) &&
        ((result = func_006D9678(context, operation)) == 0)) {
        result = func_006D88A8(context, buffer, length, mode);
    }
    /* Step 3. Clean up the temporary record. */
    if (supplied == 0) {
        func_006D87C0(local);
    }
    return result;
}
