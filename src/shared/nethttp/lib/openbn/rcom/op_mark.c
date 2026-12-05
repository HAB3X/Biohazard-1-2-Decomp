// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_mark.c). */
/*
 * op_mark: labels and navigation in the BER tree of the RCOM interpreter.
 */
/*
 * Modes 0-3 record or jump to labels (mode 1/2 also choose whether the next
 * item goes under or after the current one); modes 8-10 move up to `op2` links
 * from the current item and store in register `op1` how many were taken.
 */

#include "nethttp/rcom-1.1.0/op_ctx.h"
