// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/nethttp/posix -I/Users/marcuschandler/Developer/outbreak-decomp/scratch-https3/posix2 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_if.c). */
/*
 * op_if and op_maths: conditional jump and arithmetic opcodes of the RCOM
 * BER interpreter.
 */
/*
 * Compares the operand `op1` with 0 (mode 0 ==, 1 !=, 2 <=, 3 >=, 4 <, 5 >)
 * and, if true, jumps to label `label | labelHi << 8`. Mode 6 saves the pc in a
 * register and jumps (a call), mode 7 sets the pc to the operand (a return).
 */

#include "nethttp/rcom-1.1.0/op_ctx.h"
