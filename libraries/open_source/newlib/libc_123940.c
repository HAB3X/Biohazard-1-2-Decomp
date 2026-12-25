// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_123940.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_123940.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define vfiprintf vfprintf

typedef __builtin_va_list va_list;

#define va_start(v,l) __builtin_stdarg_start((v),l)
#define va_end(v) __builtin_va_end(v)

extern int vfiprintf(void* p, const char* fmt, va_list ap);

/* Writes formatted text to a file (the C library's fiprintf: the smaller printf that cannot print decimal numbers).
   In: `p`, the file; `fmt`, the text with places for values; then the values. Out: how many characters were written.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_123940.c Libc_Fiprintf
int Libc_Fiprintf(void* p, const char* fmt, ...)  {
  int ret;
  va_list ap;
  va_start (ap, fmt);
  ret = vfiprintf (p, fmt, ap);
  va_end (ap);
  return ret;
}

extern struct reent_00123A28 { int _errno; };

/* Turns a file mode written as text into the flags the file functions use (newlib's __sflags). "r" is read, "w" is
   write from empty, "a" is add to the end; a "+" allows both reading and writing. In: `ptr`, the library's working
   record; `mode`, the text; `optr`, where to put the flags for the system's open call. Out: the file record's flags,
   or 0 for an unknown mode (error 22, "bad value", is noted).
   The numbers (newlib's names): for the file record 0x0004 may read, 0x0008 may write, 0x0010 may do both, 0x0100
   always add at the end; for the system's open call 0 read only, 1 write only, 2 both, 0x8 add at the end, 0x200
   make the file if missing, 0x400 empty it first.
   Name: from Syphon Filter's decomp; newlib's own name is __sflags. fopen's worker (Newlib_FopenR) calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_123940.c Newlib_Sflags
int Newlib_Sflags(struct reent_00123A28* ptr, const char* mode, int* optr)  {
  register int ret, m, o;

  switch (mode[0])
    {
    /* "r": read only. */
    case 'r':
      ret = 0x0004;
      m = 0;
      o = 0;
      break;

    /* "w": write only; make the file if missing, and empty it. */
    case 'w':
      ret = 0x0008;
      m = 1;
      o = 0x200 | 0x400;
      break;

    /* "a": write only, always at the end; make the file if missing. */
    case 'a':
      ret = 0x0008 | 0x0100;
      m = 1;
      o = 0x200 | 0x8;
      break;

    default:
      ptr->_errno = 22;
      return (0);
    }
  /* A "+" in the second or third place: read and write. */
  if (mode[1] && (mode[1] == '+' || mode[2] == '+'))
    {
      ret = 0x0010;
      m = 2;
    }
  *optr = m | o;
  return ret;
}
