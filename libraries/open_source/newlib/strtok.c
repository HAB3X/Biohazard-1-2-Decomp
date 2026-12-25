// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > strtok.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libc/string/strtok.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define _impure_ptr D_001EBD70
#define strtok_r func_0010C558
#ifdef VERSION_F2   /* File 2's names for these */
#define D_001EBD70 _impure_ptr
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define func_0010C558 strtok_r
#endif
#include "libc/stdlib_3.h"
#include "libc/string_4.h"
#include "libc/reent_2.h"


/* Splits a text into pieces at any of the given separator characters, one piece for each call (the C library's
   strtok). In: `s`, the text on the first call and 0 on later calls; `delim`, the separators. Out: the next piece, or
   0 when there are no more.
   Name: the C library's own name, as ICO's decomp has it. The start-up code uses it to read the build's date stamp
   (Build_MakeStamp, gameinit.c).
   Games: Both games; File 2 also has its own copy in libc_11_f2.c.
   Versions: Japanese. */
// src: ICO sce/libc/string/strtok.c strtok
int strtok(int s, int sep) {
    /* The C library's working record keeps, 0x5C bytes in, where the last cut ended. */
    return strtok_r(s, sep, (int)_impure_ptr + 0x5C);
}
