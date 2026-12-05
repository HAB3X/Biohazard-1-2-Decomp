// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define D_00C3F1BC app_locks
#define func_00BC0748 R_lock_ctrl
#define func_00BC0A88 R_free
#define func_00BD9F08 sk_pop
#define func_00BDA038 sk_free
#include "pes6/https/lock_names.h"

extern char *func_00BD9F08(STACK *stack);
extern void func_00BDA038(STACK *stack);

extern char D_0071D598[];
// src: PES6 src/overlays/https/func_00BC0538.c func_00BC0538
void func_006EFA58(void) {
    func_00BC0748(CRYPTO_LOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598 /* "./os/lock/../../os/lock/r_lock.c" */, 174);
    if (D_00C3F1BC) {
        while (D_00C3F1BC->num)
            func_00BC0A88(func_00BD9F08(D_00C3F1BC));
        func_00BDA038(D_00C3F1BC);
        D_00C3F1BC = 0;
    }
    func_00BC0748(CRYPTO_UNLOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598 /* "./os/lock/../../os/lock/r_lock.c" */, 188);
}
