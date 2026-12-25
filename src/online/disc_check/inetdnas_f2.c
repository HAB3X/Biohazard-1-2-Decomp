/* FILE 2 ONLY | online > disc check > inetdnas_f2.c */
/* INSDNAS.BIN (File 2): the DNAS installer's step functions (DNAS is Sony's disc and network check; this part of it
   unpacks protected data the server sent, such as the game's online update). Each call runs one step; the caller keeps
   the step number and calls again next frame until the answer is not 0. The library functions underneath (func_006C97A0
   and the rest) are not worked out yet.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "online_disc_check_f2_decls.h"

s32 func_006C97A0(void);
void func_006C97D0(void);

/* Gives the last library answer the steps below kept (D_0024B50C; below 0 is an error).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006AF080(void) {
    return D_0024B50C;
}

/* Unpacks one block of protected data, one step per call: arg2 and arg3 are the library's two buffers (for the update:
   the patch work and the data received), limit the most bytes allowed. Returns the data's size in bytes once done, -1
   after a failure, 0 while it is still going. No direct caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006AF090(s8 *step, s32 unused, void *arg2, void *arg3, s32 limit) {
    /* Step map (*step): 0 open the library; 10 read the data and its size (too big fails); 11 hand it on; 15 close; 99
       failed (close, answer -1); 100 done (answer the size). */
    switch (*step) {
    case 0:
        *step = 10;
        D_0024B508 = 0;
        D_0024B50C = func_006C97A0();
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 10:
        (*step)++;
        D_0024B50C = func_006CF888(arg3, arg2, &D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        } else if (limit < D_0024B508) {
            *step = 99;
        }
        break;
    case 11:
        *step = 15;
        D_0024B50C = func_006CF8D8(arg3, D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 15:
        *step = 100;
        func_006C97D0();
        break;
    case 99:
        *step = 0;
        func_006C97D0();
        return -1;
    case 100:
        *step = 0;
        return D_0024B508;
    }
    return 0;
}

/* The same steps as func_006AF090 with two other library calls (func_006C97E8, func_006CA128). File 2's network set-up
   (ms_net_patch_set, step 0x46) calls it every frame to unpack the online update into the patch work (at most 0x8000
   bytes, 32 KB). Returns the size in bytes once done, -1 after a failure, 0 while it is still going.

   @bug: step 11 passes `handle`, which nothing sets.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006AF1D0(s8 *step, s32 unused, void *arg2, void *arg3, s32 limit) {
    s32 handle;

    /* Step map (*step): 0 open the library; 10 read the data and its size (too big fails); 11 hand it on; 15 close; 99
       failed (close, answer -1); 100 done (answer the size). */
    switch (*step) {
    case 0:
        *step = 10;
        D_0024B508 = 0;
        D_0024B50C = func_006C97A0();
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 10:
        (*step)++;
        D_0024B50C = func_006C97E8(arg3, arg2, &D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        } else if (limit < D_0024B508) {
            *step = 99;
        }
        break;
    case 11:
        *step = 15;
        /* match: the game loads the unset local from its stack slot, so it lived in memory: proven from its code.
           Read here through a cast of its own address, the smallest form that does it (lead ruling 2026-12-24);
           the original's spelling (a cast, a union or a volatile) is not known. */
        D_0024B50C = func_006CA128(*(s32 *)&handle, D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 15:
        *step = 100;
        func_006C97D0();
        break;
    case 99:
        *step = 0;
        func_006C97D0();
        return -1;
    case 100:
        *step = 0;
        return D_0024B508;
    }
    return 0;
}
