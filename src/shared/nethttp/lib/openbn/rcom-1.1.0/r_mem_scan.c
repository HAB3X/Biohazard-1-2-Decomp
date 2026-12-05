// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mem.c). */
/*
 * The memory functions of RCOM: R_malloc, R_realloc, R_free and their locked forms, and the
 * functions an application installs behind them (R_mem_ctrl, R_set/get[_locked]_mem_functions).
 */
/* The mode and the five hooks, which start as the functions of the C library. */

#include "openbn/rcom-1.1.0/r_com.h"

#include <stdlib.h>
