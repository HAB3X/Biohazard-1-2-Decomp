// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2_0_kprintf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef char *va_list;

#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - (8 - __builtin_args_info(0)) * 8)

void kvprintf(const char *fmt, va_list ap);

/* Prints a line of debug text, built from a pattern and values (see kvprintf), to the console's serial port (a socket
   for a developer's cable). Only developers can see it.
   Sony's code calls it to report problems: printfloat, the helper job (topThread), InitTLB32MB and the debug text
   handler.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/kprintf2.c kprintf
void kprintf(const char *format, ...)  {
    va_list ap;

    va_start(ap, format);
    kvprintf(format, ap);
}
