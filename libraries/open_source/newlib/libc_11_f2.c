// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > libc_11_f2.c */
/* main: Sony and C runtime library code (libc).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* newlib's reentrancy data, as far as strtok needs it */
struct _reent {
    char pad00[0x5C];
    char *_strtok_last; /* 0x5C */
};

extern struct _reent *_impure_ptr;
extern char *strtok_r(char *s, const char *delim, char **lasts);

/* Splits a text into pieces at any of the given separator characters, one piece for each call (the C library's
   strtok). In: `s`, the text on the first call and 0 on later calls; `delim`, the separators. Out: the next piece, or
   0 when there are no more.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_11.c strtok
char *strtok(char *s, const char *delim) {
    return strtok_r(s, delim, &_impure_ptr->_strtok_last);
}
