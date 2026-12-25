// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > unidentified > copy in netdnas > func_00BBA190_f1.c */
/* netdnas: one-shot use of a processing context, the other way round from func_006EA090: prepares the caller's context,
   or a temporary 240-byte one on the stack, applies the options, runs the operation (func_006E9F40) and then takes the
   result into the buffer (func_006E9170). Part of the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA190.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
#include "ssl/netdnas_sslc.h"

extern s32 D_006E8B78(void *, void *, u64 *, s32, void *, s32); /* the callback a temporary context is given */
extern void func_006E8D68(void *context);
extern void func_006E8DC8(void *context, OperationCallback callback);
extern s32 func_006E8DD8(void *context, void *options);
extern void func_006E9088(void *context);
extern void func_006E9110(void *context);
extern s32 func_006E9170(void *context, void *buffer, s32 *length, s32 mode);
extern s32 func_006E9F40(void *context, void *operation);

/* Runs one whole encryption-library operation in a single call, in the form that produces data: the result's length
   comes back through `length`. It differs from func_006EA090 in running the operation before handling the data
   (func_006EA090 feeds the data in first). A "context" is the working record such an operation keeps its state in; when
   the caller gives none, a temporary one is made in this function's own memory (its "stack") and thrown away after. It
   belongs to the encryption library (SSL: the code that keeps an internet connection private) that the online disc
   check (DNAS, Sony's check that the disc is genuine before the game goes online) uses to talk to Sony's servers. Its
   own name and its helpers' names are still their places in memory: the library's names are not known.
   In: `supplied`, a working record to use (0 for a temporary one); `options`, settings to apply (0 for none);
   `operation`, the operation; `buffer`, where the result goes; `length`, its length, given back; `mode`, passed on to
   the collecting step (what it switches is not known yet). Out: 0, or the first step's error.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA190.c func_00BBA190
s32 func_006EA180(u8 *supplied, void *options, void *operation, void *buffer, s32 *length, s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    /* Step 1. Set up the working record: a temporary one here, or the caller's, reset. */
    if (supplied == 0) {
        func_006E8D68(local);
        func_006E8DC8(local, D_006E8B78);
        context = local;
    } else {
        func_006E9110(supplied);
        context = supplied;
    }
    /* Step 2. Apply the options, run the operation, then collect the result. */
    if (((options == 0) || ((result = func_006E8DD8(context, options)) == 0)) &&
        ((result = func_006E9F40(context, operation)) == 0)) {
        result = func_006E9170(context, buffer, length, mode);
    }
    /* Step 3. Clean up the temporary record. */
    if (supplied == 0) {
        func_006E9088(local);
    }
    return result;
}
