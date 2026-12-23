/* FILE 2 ONLY | online > disc check > inetdnas_f2.c */
/* INSDNAS.BIN (File 2): the steps of the DNAS installer, one per call. */
#include "common.h"
#include "online_disc_check_f2_decls.h"

s32 func_006C97A0(void);
void func_006C97D0(void);

/* The last result of the steps below.
   File 2 only. */
s32 func_006AF080(void) {
    return D_0024B50C;
}

/* One step per call: sets up with func_006C97A0, gets the data with func_006CF888 into arg3 and arg2 (refused
   when longer than `limit`), hands it to func_006CF8D8, then closes. The data's size once done, -1 after a failure,
   0 otherwise.
   File 2 only. */
s32 func_006AF090(s8 *step, s32 unused, void *arg2, void *arg3, s32 limit) {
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

#ifdef NON_MATCHING /* func_006AF1D0: one instruction short: step 11 passes handle, which nothing sets, and the game
   loads it from its stack slot; the compiler drops the read of an unset local unless it is volatile. Tried it as a
   one-element array and a struct member.
   ng-rest (23 Dec): it matches when `handle` is a one-member struct (`typedef struct { s32 v; } T;`) PASSED BY
   VALUE (func_006CA128's first parameter of that type): a by-value aggregate is built in the local's stack slot.
   Not landed: nothing shows the parameter's type (func_006CA128 hands it on, and the function it calls never reads
   it), so it waits for the lead's ruling. Levels 0-4 and the optimiser pragmas: no. */
/* The same steps with func_006C97E8 and func_006CA128.
   @bug: step 11 passes `handle`, which nothing sets.
   File 2 only. */
s32 func_006AF1D0(s8 *step, s32 unused, void *arg2, void *arg3, s32 limit) {
    s32 handle;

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
        D_0024B50C = func_006CA128(handle, D_0024B508);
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
#endif
