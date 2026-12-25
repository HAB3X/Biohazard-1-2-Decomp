// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > ungetc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/ungetc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_mallocr.h"


/* Makes more room for characters pushed back onto a file with ungetc. In: `fp`, the file. Out: 0, or -1 when there is
   no memory.
   Name: newlib's own name, as Digimon World 4's decomp has it. ungetc calls it; the C library's text reader
   (__svfscanf) pushes characters back with ungetc.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/ungetc.c __submore
int __submore(register FILE *fp) {
  register int i;
  register unsigned char *p;
  /* The first time, the few bytes inside the file record are in use: move to 1,024 bytes from the pool. Pushed-back
     characters sit at the end of the area, so they are copied to its end. */
  if (fp->_ub._base == fp->_ubuf)
    {
      if ((p = (unsigned char *) _malloc_r (fp->_data, (size_t) 1024)) == 0)
        return (-1);
      fp->_ub._base = p;
      fp->_ub._size = 1024;
      p += 1024 - sizeof (fp->_ubuf);
      for (i = sizeof (fp->_ubuf); --i >= 0;)
        p[i] = fp->_ubuf[i];
      fp->_p = p;
      return 0;
    }
  /* After that, double the memory each time, and move the characters to the new end. */
  i = fp->_ub._size;
  p = (unsigned char *) _realloc_r (fp->_data, (void *) (fp->_ub._base), i << 1);
  if (p == 0)
    return (-1);
  (void) memcpy ((void *) (p + i), (void *) p, (size_t) i);
  fp->_p = p + i;
  fp->_ub._base = p;
  fp->_ub._size = i << 1;
  return 0;
}


/* Pushes one character back onto a file, so the next read returns it again (the C library's ungetc). In: `c`, the
   character; `fp`, the file. Out: the character, or -1 on failure.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/ungetc.c ungetc
int ungetc(int c, register FILE *fp) {
  if (c == EOF)
    return EOF;
  CHECK_INIT (fp);
  /* Step 1. The file is no longer at its end. A file in writing state is switched to reading, if it is open for both;
     pending writes are sent first. */
  fp->_flags &= ~__SEOF;
  if ((fp->_flags & __SRD) == 0)
    {
      if ((fp->_flags & __SRW) == 0)
        return (-1);
      if (fp->_flags & __SWR)
        {
          if (fflush (fp))
            return (-1);
          fp->_flags &= ~__SWR;
          fp->_w = 0;
          fp->_lbfsize = 0;
        }
      fp->_flags |= __SRD;
    }
  c = (unsigned char) c;
  /* Step 2. Characters are already pushed back: add this one in front, making more room if needed. */
  if (HASUB (fp))
    {
      if (fp->_r >= fp->_ub._size && __submore (fp))
        return (-1);
      *--fp->_p = c;
      fp->_r++;
      return c;
    }
  /* Step 3. The character is the very one just read: simply step back one place. */
  if (fp->_bf._base != 0 && fp->_p > fp->_bf._base && fp->_p[-1] == c)
    {
      fp->_p--;
      fp->_r++;
      return c;
    }
  /* Step 4. Otherwise start a push-back area in the file record: remember where reading had got to, and read from the
     area for now. */
  fp->_ur = fp->_r;
  fp->_up = fp->_p;
  fp->_ub._base = fp->_ubuf;
  fp->_ub._size = sizeof (fp->_ubuf);
  fp->_ubuf[sizeof (fp->_ubuf) - 1] = c;
  fp->_p = &fp->_ubuf[sizeof (fp->_ubuf) - 1];
  fp->_r = 1;
  return c;
}
