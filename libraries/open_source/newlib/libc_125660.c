// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_125660.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125660.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* merge_units: end func_00125660 */

/* merge_units: begin func_00125D88 */

/* Turns the next character of a text into its wide form (the worker behind the C library's mbtowc). In this plain
   build every character is one byte, so it is copied as it is. In: `pwc`, where to put it; `s`, the text; `n`, how
   many bytes may be looked at. Out: 1 for a character, 0 at the end of the text or when no text is given, -1 when `n`
   is 0.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_125660.c _mbtowc_r
int _mbtowc_r(void *r, int *pwc, const char *s, unsigned int n, void *state)  {
  int dummy;
  unsigned char *t = (unsigned char *)s;
  if (pwc == 0)
    pwc = &dummy;
  if (s != 0 && n == 0)
    return -1;
  if (s == 0)
    return 0;
  *pwc = (int)*t;
  return (*t != '\0');
}
