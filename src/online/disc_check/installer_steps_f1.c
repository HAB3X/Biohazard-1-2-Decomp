/* FILE 1 JP/US ONLY | online > disc check > installer_steps_f1.c */
/* NETDNAS.BIN (File 1): the DNAS installer's step functions (DNAS is Sony's disc and network check; this part of it
   handles protected data, such as the game's online update), the same code as File 2's INSDNAS.BIN (inetdnas_f2.c).
   Each call runs one step; the caller keeps the step number and calls again next frame until the answer is not 0. The
   library functions underneath (func_00734650 and the rest) are not worked out yet.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "online_disc_check_f1_decls.h"

s32 func_00734650(void);
void func_00734680(void);

/* Unpacks one block of protected data (data locked by Sony's DNAS library, the disc-check library, so only a real disc
   can use it), one step per call; the same job as File 2's func_006AF090. arg2 and arg3 are the two pieces of memory
   the library works in, limit the most bytes allowed. File 1's network set-up (ms_net_patch_set, step 0x22) runs it
   every frame on the kept online update (a fix to the game's code from the server; at most 32 KB). Returns the size in
   bytes once done, -1 after a failure, 0 while it is still going. The library calls it makes have no names yet:
   func_00734650 opens the library, func_0073A738 reads the data and its size, func_0073A788 hands it on, func_00734680
   closes it. D_0023C23C keeps the size and D_0023C244 the library's last answer.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_00743E10(s8 *step, s32 arg1, void *arg2, void *arg3, s32 limit) {
    /* Step map (*step): 0 open the library; 10 read the data and its size (too big fails); 11 hand it on; 15 close; 99
       failed (close, answer -1); 100 done (answer the size). */
    switch (*step) {
    case 0:
        *step = 10;
        D_0023C23C = 0;
        D_0023C244 = func_00734650();
        if (D_0023C244 < 0) {
            *step = 99;
        }
        break;
    case 10:
        (*step)++;
        D_0023C244 = func_0073A738(arg3, arg2, &D_0023C23C);
        if (D_0023C244 < 0) {
            *step = 99;
        } else if (limit < D_0023C23C) {
            *step = 99;
        }
        break;
    case 11:
        *step = 15;
        D_0023C244 = func_0073A788(arg3, D_0023C23C);
        if (D_0023C244 < 0) {
            *step = 99;
        }
        break;
    case 15:
        *step = 100;
        func_00734680();
        break;
    case 99:
        *step = 0;
        func_00734680();
        return -1;
    case 100:
        *step = 0;
        return D_0023C23C;
    }
    return 0;
}

#ifdef NON_MATCHING /* func_00743F50: as File 2's func_006AF1D0: the game loads the unset handle from its stack slot;
   it reads a number that was never set (see the @bug below). File 2's twin rebuilds the original by reading it
   through its own address (lead ruling, 2026-12-24); this one cannot be compared, because no File 1 program in the
   tree holds 0x00743F50 (it is called by its address), so it stays a draft (code not yet proven to rebuild the
   original). */
/* The same steps as func_00743E10 with two other calls into Sony's DNAS library (func_00734698 reads the data,
   func_00734FD8 hands it on; real names not known yet). File 1's network set-up (ms_net_patch_set) runs it every frame
   to unpack the online update into the patch's work copy (at most 32 KB). Returns the size in bytes once done, -1 after
   a failure, 0 while it is still going.
   @bug: step 11 passes `handle`, which nothing sets, so the library gets whatever number was left in that memory. What
   that does in the game is not known.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_00743F50(s8 *step, s32 arg1, void *arg2, void *arg3, s32 limit) {
    s32 handle;

    /* Step map (*step): 0 open the library; 10 read the data and its size (too big fails); 11 hand it on; 15 close; 99
       failed (close, answer -1); 100 done (answer the size). */
    switch (*step) {
    case 0:
        *step = 10;
        D_0023C23C = 0;
        D_0023C244 = func_00734650();
        if (D_0023C244 < 0) {
            *step = 99;
        }
        break;
    case 10:
        (*step)++;
        D_0023C244 = func_00734698(arg3, arg2, &D_0023C23C);
        if (D_0023C244 < 0) {
            *step = 99;
        } else if (limit < D_0023C23C) {
            *step = 99;
        }
        break;
    case 11:
        *step = 15;
        D_0023C244 = func_00734FD8(handle, D_0023C23C);
        if (D_0023C244 < 0) {
            *step = 99;
        }
        break;
    case 15:
        *step = 100;
        func_00734680();
        break;
    case 99:
        *step = 0;
        func_00734680();
        return -1;
    case 100:
        *step = 0;
        return D_0023C23C;
    }
    return 0;
}
#endif
