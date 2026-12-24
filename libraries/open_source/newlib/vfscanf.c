// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > vfscanf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/vfscanf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_stdio.h"
#include "cri/stdlib_2.h"
#include "libc/ctype_2.h"
#include "cri/stdlib_2.h"

char *__sccl(char *tab, char *fmt);

/* Builds the table of allowed characters for a "%[...]" pattern in scanf. "[abc]" allows a, b and c; "[a-z]" allows a
   range; a "^" at the front turns the set round, allowing everything else. In: `tab`, the 256-entry table to fill;
   `fmt`, the pattern just after "[". Out: the place in the pattern just after the closing "]".
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/vfscanf.c __sccl
char * __sccl(register char *tab, register char *fmt)  {
  register int c, n, v;
  /* Step 1. A "^" at the front: start with everything allowed, and take characters out. */
  c = *fmt++;
  if (c == '^')
    {
      v = 1;
      c = *fmt++;
    }
  else
    v = 0;
  /* Step 2. Set the whole table to the starting value. */
  for (n = 0; n < 256; n++)
    tab[n] = v;
  if (c == 0)
    return fmt - 1;
  v = 1 - v;
  /* Step 3. Go through the pattern's characters, marking each. A "-" between two characters marks the whole range. "]"
     ends the set. */
  for (;;)
    {
      tab[c] = v;
    doswitch:
      n = *fmt++;
      switch (n)
        {
        case 0:
          return fmt - 1;
        case '-':
          n = *fmt;
          if (n == ']' || n < c)
            {
              c = '-';
              break;
            }
          fmt++;
          do
            {
              tab[++c] = v;
            }
          while (c < n);
          goto doswitch;
          break;
        case ']':
          return fmt;
        default:
          c = n;
          break;
        }
    }
}
