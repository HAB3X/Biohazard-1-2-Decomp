// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_123940.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define vfiprintf vfprintf

extern void Newlib_CleanupR(void);
extern void Newlib_Std(void* ptr, int flags, int file, void* data);
typedef struct { char b[0x58]; } FILE_00123940;
extern struct glue_00123940 { struct glue_00123940* _next; int _niobs; FILE_00123940* _iobs; };
typedef struct { char pad0[0x38]; int __sdidinit; void (*__cleanup)(void); char pad1[0x1D8-0x40]; struct glue_00123940 __sglue; FILE_00123940 __sf[3]; } reent_00123940;
void __sinit(reent_00123940* s);

typedef __builtin_va_list va_list;
#define va_start(v,l) __builtin_stdarg_start((v),l)
#define va_end(v) __builtin_va_end(v)
extern int vfiprintf(void* p, const char* fmt, va_list ap);

// src: SYPHON src/lib/libc/libc_123940.c Libc_Fiprintf
int Libc_Fiprintf(void* p, const char* fmt, ...) {
  int ret;
  va_list ap;
  va_start (ap, fmt);
  ret = vfiprintf (p, fmt, ap);
  va_end (ap);
  return ret;
}

extern struct reent_00123A28 { int _errno; };

// src: SYPHON src/lib/libc/libc_123940.c Newlib_Sflags
int Newlib_Sflags(struct reent_00123A28* ptr, const char* mode, int* optr) {
  register int ret, m, o;

  switch (mode[0])
    {
    case 'r':
      ret = 0x0004;
      m = 0;
      o = 0;
      break;

    case 'w':
      ret = 0x0008;
      m = 1;
      o = 0x200 | 0x400;
      break;

    case 'a':
      ret = 0x0008 | 0x0100;
      m = 1;
      o = 0x200 | 0x8;
      break;

    default:
      ptr->_errno = 22;
      return (0);
    }
  if (mode[1] && (mode[1] == '+' || mode[2] == '+'))
    {
      ret = 0x0010;
      m = 2;
    }
  *optr = m | o;
  return ret;
}

