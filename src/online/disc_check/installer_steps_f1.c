/* FILE 1 JP/US ONLY | online > disc check > installer_steps_f1.c */
/* NETDNAS.BIN (File 1): the steps of the DNAS installer, one per call; the same code as INSDNAS.BIN's in File 2. */
#include "common.h"
#include "online_disc_check_f1_decls.h"

s32 func_00734650(void);
void func_00734680(void);

/* One step per call: sets up with func_00734650, gets the data with func_0073A738 into arg3 and arg2 (refused when
   longer than `limit`), hands it to func_0073A788, then closes. The data's size once done, -1 after a failure, 0
   otherwise.
   File 1 JP/US only. */
s32 func_00743E10(s8 *step, s32 arg1, void *arg2, void *arg3, s32 limit) {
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
   only a volatile local kept the read. 2026-12-24: File 2's twin now matches with the local read through a cast of
   its own address (`*(s32 *)&handle`, lead ruling); this one cannot be compared, because no File 1 program in the
   tree holds 0x00743F50 (it is called by address), so it stays a draft. */
/* The same steps with func_00734698 and func_00734FD8.
   @bug: step 11 passes `handle`, which nothing sets.
   File 1 JP/US only. */
s32 func_00743F50(s8 *step, s32 arg1, void *arg2, void *arg3, s32 limit) {
    s32 handle;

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
