// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > locale.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/locale.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_reent.h"
#include "cri/string_2.h"
#include "libc/newlib_locale.h"

extern char C_locale[];
extern char empty_locale[];
extern struct lconv lconv;


/* Sets the language rules the C library follows (the worker behind setlocale). Only the plain "C" rules exist here.
   In: `ptr`, the library's working record; `category`; `locale`, the rules' name, or 0 to just ask. Out: "C", or 0
   when other rules are asked for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/locale.c _setlocale_r
char *_setlocale_r(struct _reent *ptr, int category, const char *locale) {
    if (locale) {
        if (strcmp(locale, C_locale) && strcmp(locale, empty_locale)) {
            return 0;
        }
        ptr->_current_category = category;
        ptr->_current_locale = locale;
    }
    return C_locale;
}


/* Gives the C library's number-formatting rules: the decimal point and so on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/locale.c _localeconv_r
struct lconv *_localeconv_r(struct _reent *ptr) {
    return &lconv;
}


/* Sets the language rules the C library follows; only the plain "C" rules exist here.
   Games: Both games; File 2 also has its own copy in locale_1_f2.c.
   Versions: Japanese. */
// src: DW4 src/newlib/locale.c setlocale
char *setlocale(int category, const char *locale) {
    return _setlocale_r(_REENT, category, locale);
}


/* Gives the C library's number-formatting rules.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/locale.c localeconv
struct lconv *localeconv(void) {
    return _localeconv_r(_REENT);
}
