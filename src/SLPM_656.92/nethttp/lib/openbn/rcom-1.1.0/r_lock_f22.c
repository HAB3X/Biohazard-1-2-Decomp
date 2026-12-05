// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_lock.c). */
#define R_lockids_free func_006EFA58
/*
 * The locks and thread ids of RCOM (R_lock_*, R_thread_*, R_locked_add, R_lockid_new,
 * R_lockids_free): the names of the 27 static locks and of the ones the application adds, and the
 * callbacks an application installs.
 */
/* The three callbacks, the names of the 27 static locks (the CRYPTO_LOCK_* of SSLeay and four of
 * RCOM) and the application locks. */

#include <string.h>
#include <unistd.h>
#include "openbn/sslc-2.1.0/crypto/buffer/buffer.h"

#define R_LOCK_FILE "./os/lock/../../os/lock/r_lock.c"

#include "openbn/rcom-1.1.0/r_com.h"

#include "openbn/sslc-2.1.0/crypto/stack/stack.h"

extern STACK *app_locks;

extern char D_0070C598[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0070C598
// src: OPENBN ref/rcom-1.1.0/r_lock.c R_lockids_free
#line 99
void R_lockids_free(void) {
    char *p;

    R_lock_ctrl(9, 24, R_LOCK_FILE, 174);

    if (app_locks != 0) {
        while (*(int *)app_locks != 0) {
            p = sk_pop(app_locks);
            R_free(p);
        }
        sk_free(app_locks);
        app_locks = 0;
    }

    R_lock_ctrl(10, 24, R_LOCK_FILE, 188);
}
