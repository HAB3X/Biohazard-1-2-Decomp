// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > strtok.c */
/* newlib: splitting a text at separator characters.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libc/string/strtok.c.
   The words these comments use are explained in libraries/README.md. */
#include "libc/stdlib_3.h"
#include "libc/string_4.h"
#include "libc/reent_2.h"


/* Splits a text into pieces at any of the given separator characters, one piece for each call (the C library's
   strtok). In: `s`, the text on the first call and 0 on later calls; `sep`, the separators. Out: the next piece, or
   0 when there are no more.
   Name: the C library's own name, as ICO's decomp has it. The start-up code uses it to read the build's date stamp
   (Build_MakeStamp, gameinit.c). */
// src: ICO sce/libc/string/strtok.c strtok
char *strtok(char *s, const char *sep) {
    /* The C library's working record keeps where the last cut ended. */
    return strtok_r(s, sep, &_impure_ptr->strtok_last);
}
