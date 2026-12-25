// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > locale_f2.c */
/* The C library (newlib): finding an environment variable.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libc/locale/locale.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "libc/reent_2.h"

char *_findenv_r(struct Reent *data, const char *name, int *offset);

/* Looks up a named setting in the program's list of settings (its "environment"). In: `name`; `offset`, where to put
   the setting's place in the list. Out: the setting's value, or 0.
   Name: newlib's own name, the symbol it is linked under (ICO's decomp has the same bytes under the name setlocale).
   Who calls it: no C in File 2's tree yet; it gives 0 because the list of settings is empty on the PS2.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libc/locale/locale.c setlocale
char *_findenv(const char *name, int *offset) {
    return _findenv_r(_impure_ptr, name, offset);
}
