// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > vfprintf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/vfprintf.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_locale.h"
#include "libc/newlib_mprec.h"
#include "libc/math_2.h"

int exponent(char *, int, int);

/* Writes out the pieces of text a formatting call has gathered, and empties the list. In: `fp`, the file; `uio`, the
   list. Out: 0, or the write's error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/vfprintf.c __sprint
int __sprint(FILE *fp, register struct __suio *uio)  {
        register int err;
        if (uio->uio_resid == 0) {
                uio->uio_iovcnt = 0;
                return (0);
        }
        err = __sfvwrite(fp, uio);
        uio->uio_resid = 0;
        uio->uio_iovcnt = 0;
        return (err);
}

/* Formats text for a file that has no holding memory, by collecting the output in 1,024 bytes of the function's own
   short-lived working memory and writing it out in one go at the end. Without this each character would be a separate
   write. In: `fp`, the file; `fmt`, `ap`, the format and values. Out: the characters written, or -1.
   Name: newlib's own name, as Digimon World 4's decomp has it. vfprintf calls it for such a file.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/vfprintf.c __sbprintf
int __sbprintf(register FILE *fp, const char *fmt, va_list ap)  {
        int ret;
        FILE fake;
        unsigned char buf[1024];
        /* Make a stand-in file record that writes to the same file but has the temporary holding memory. */
        fake._data = fp->_data;
        fake._flags = fp->_flags & ~__SNBF;
        fake._file = fp->_file;
        fake._cookie = fp->_cookie;
        fake._write = fp->_write;
        fake._bf._base = fake._p = buf;
        fake._bf._size = fake._w = sizeof(buf);
        fake._lbfsize = 0;
        /* Format into it, send what it holds, and copy any error mark back to the real file. */
        ret = vfprintf(&fake, fmt, ap);
        if (ret >= 0 && fflush(&fake))
                ret = (-1);
        if (fake._flags & __SERR)
                fp->_flags |= __SERR;
        return (ret);
}

/* The C library's vfprintf: writes text into a file, filling in the values the format text asks for ("%d" a whole
   number, "%s" a text and so on). It is the worker behind printf and its relatives. In: `fp`, the file; `fmt`, the
   format text; `ap`, the values. Out: how many letters were written, or -1 on an error.
   Name: the C library's own name, as Digimon World 4's decomp has it. printf calls it; many parts of the game print
   developer messages with printf (start-up, settings, file systems), which a player never sees.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/vfprintf.c vfprintf
int
vfprintf(FILE * fp ,
        const char *fmt0 ,
        va_list ap)  {
  CHECK_INIT (fp);
  return _vfprintf_r (fp->_data, fp, fmt0, ap);
}

int
_vfprintf_r(struct _reent *data ,
        FILE * fp ,
        const char *fmt0 ,
        va_list ap);

/* Writes the exponent part of a number in scientific form, such as "e+05". In: `p0`, where to write; `exp`, the
   exponent; `fmtch`, the letter to use ("e" or "E"). Out: how many characters were written.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/vfprintf.c exponent
int exponent(char *p0, int exp, int fmtch)  {
        register char *p, *t;
        char expbuf[308];
        p = p0;
        *p++ = fmtch;
        /* The sign. */
        if (exp < 0) {
                exp = -exp;
                *p++ = '-';
        }
        else
                *p++ = '+';
        /* The digits, worked out from the right. At least two are written. */
        t = expbuf + 308;
        if (exp > 9) {
                do {
                        *--t = ((exp % 10) + '0');
                } while ((exp /= 10) > 9);
                *--t = ((exp) + '0');
                for (; t < expbuf + 308; *p++ = *t++);
        }
        else {
                *p++ = '0';
                *p++ = ((exp) + '0');
        }
        return (p - p0);
}
