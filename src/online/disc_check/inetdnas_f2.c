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

/* Answers the last answer of Sony's DNAS library (the disc-check library, which also unpacks the protected online
   update) that the steps below kept in D_0024B50C; below 0 is an error. It sits in File 2's INSDNAS program at the same
   place as NETDNAS's InetDNAS2ConnectGetError; no caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006AF080(void) {
    return D_0024B50C;
}

/* Unpacks one block of protected data (data locked by Sony's DNAS library so only a real disc can use it, such as the
   online update), one step per call: arg2 and arg3 are the two pieces of memory the library works in (for the update:
   the patch's work copy and the data received), limit the most bytes allowed. Returns the data's size in bytes once
   done, -1 after a failure, 0 while it is still going. No caller was found in the C or the asm. The library calls it
   makes have no names yet: func_006C97A0 opens the library, func_006CF888 reads the data and its size, func_006CF8D8
   hands it on, func_006C97D0 closes the library; D_0024B508 keeps the size.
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

/* The same steps as func_006AF090 with two other calls into Sony's DNAS library (func_006C97E8 reads the data,
   func_006CA128 hands it on; their real names are not known yet). File 2's network set-up (ms_net_patch_set, step 0x46)
   calls it every frame to unpack the online update (a fix to the game's code downloaded from the server) into the
   patch's work copy (at most 32 KB), and the save code (own2_f2.c) to check a saved update. Returns the size in bytes
   once done, -1 after a failure, 0 while it is still going.

   @bug: step 11 passes `handle`, which nothing sets, so the library gets whatever number was left in that memory. What
   that does in the game is not known.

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
        /* Code note: the original reads `handle` from memory, where it was never set; it is read here through its own
           address to rebuild that (lead ruling 2026-12-24). How the original wrote it is not known. */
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
