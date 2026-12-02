// cc: ee-gcc2.96 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libc/locale/locale.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define _setlocale_r _findenv_r
#define setlocale func_00106860
#include "ico/stdlib.h"
#include "ico/string.h"
#include "ico/reent.h"
#include "ico/locale.h"

extern int __mb_cur_max;

extern const struct lconv lconv;

char *_setlocale_r(struct Reent *data, int category, const char *locale);

struct lconv *_localeconv_r(struct Reent *data);


// src: ICO sce/libc/locale/locale.c setlocale
char *setlocale(int category, const char *locale) {
    return _setlocale_r(_impure_ptr, category, locale);
}

struct lconv *localeconv(void);
