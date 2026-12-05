// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mtime_set.c). */
/*
 * R_mtime and R_mtime_set.
 */
/* The scratch of the time_mi_* functions: an 8-byte header and the time. */

#include "openbn/rcom-1.1.0/r_com.h"

#include <string.h>

#include "openbn/rcom-1.1.0/time_mi.h"

// src: OPENBN ref/rcom-1.1.0/r_mtime_set.c R_mtime_set
int R_mtime_set(void) {
    R_time_set_func(R_mtime);
    return 0;
}
