// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Error.c */
/* CRI Sofdec player: error messages.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/string_2.h"
#include "libc/newlib_stdio.h"

extern char mwsfd_err_msg[256];

void mwl_callErrCb(const char *msg);

/* Reports a movie library error: builds the message from a pattern and values, printf-style, and hands it to the
   game's registered error function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Error
void MWSFSVM_Error(const char *format, ...) {
    va_list args;

    memset(mwsfd_err_msg, 0, sizeof(mwsfd_err_msg));
    __builtin_stdarg_start(args, format);
    vsprintf(mwsfd_err_msg, format, args);
    mwl_callErrCb(mwsfd_err_msg);
    __builtin_va_end(args);
}
