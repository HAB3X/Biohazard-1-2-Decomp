// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_lock.c). */
#define lock_name_raw r_lock_get_name_unsafe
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

char *lock_name_raw(int type);

extern char D_0070C598[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0070C598
// src: OPENBN ref/rcom-1.1.0/r_lock.c R_lockid_new
#line 53
int R_lockid_new(char *name) {
    char *cur;
    int i;
    int num = 0;

    num = R_lock_num();
    R_lock_ctrl(9, 24, R_LOCK_FILE, 116);

    if (name != 0) {
        for (i = 0; i < num; i++) {
            cur = lock_name_raw(i);
            if (cur != 0) {
                if (strcmp(cur, name) == 0) {
                    goto done;
                }
            }
        }
    }

    if (app_locks == 0) {
        app_locks = sk_new(0);
        if (app_locks == 0) {
            i = 0;
            goto done;
        }
    }

    cur = BUF_strdup(name);
    if (cur == 0) {
        i = 0;
        goto done;
    }

    i = sk_push(app_locks, cur);
    if (i == 0) {
        R_free(cur);
    } else {
        i += 26;
    }

done:
    R_lock_ctrl(10, 24, R_LOCK_FILE, 165);
    return i;
}
