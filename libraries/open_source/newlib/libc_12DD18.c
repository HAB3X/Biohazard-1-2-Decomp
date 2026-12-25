// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_12DD18.c */
/* Parts of newlib, the C library Sony's tools ship: printing formatted text into memory (vsprintf), writing to a
   file, and getting a file ready for writing.
   A file record's `_flags` word holds these marks (newlib's names): 0x0001 written a line at a time (__SLBF);
   0x0002 no holding memory (__SNBF); 0x0004 being read (__SRD); 0x0008 being written (__SWR); 0x0010 open for both
   reading and writing (__SRW); 0x0020 at the end (__SEOF); 0x0200 not a real file but text in memory (__SSTR).
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_12DD18.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Libc_Write write
#define Newlib_Smakebuf __smakebuf

typedef __builtin_va_list va_list;

typedef struct reent_X { char pad[0x38]; int __sdidinit; void (*__cleanup)(void); } reent_X;

typedef struct { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; void* _read; void* _write; void* _seek; int (*_close)(void*); unsigned char* _ub_base; int _ub_size; unsigned char* _up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1]; unsigned char* _lb_base; int _lb_size; int _blksize; int _offset; reent_X* _data; } FILE_X;

extern reent_X* _impure_ptr;

extern void __sinit(reent_X* r);

extern void _free_r(reent_X* r, void* p);

#define CHECK_INIT(fp) do { if ((fp)->_data == 0) (fp)->_data = _impure_ptr; if (!(fp)->_data->__sdidinit) __sinit ((fp)->_data); } while (0)
#define HASUB(fp) ((fp)->_ub_base != 0)
#define FREEUB(fp) { if ((fp)->_ub_base != (fp)->_ubuf) _free_r((fp)->_data, (char *)(fp)->_ub_base); (fp)->_ub_base = 0; }

extern int vfprintf(FILE_X* fp, const char* fmt, va_list ap);

// src: SYPHON src/lib/libc/libc_12DD18.c Libc_Vsprintf
int Libc_Vsprintf(char *str, const char *fmt, va_list ap) __asm__("vsprintf");

/* Writes formatted text into memory, taking the values from a ready-made list (the C library's vsprintf). In: `str`,
   where to write; `fmt`, the text with places for values; `ap`, the values. Out: how many characters were written.
   The game's on-screen text (font.c), its log file (log_file.c) and its memory and frame reports call it.
   Name: the C library's vsprintf (the symbol it is linked under); Libc_Vsprintf is our C name for it.
   Games: Both games.
   Versions: Japanese. */
int Libc_Vsprintf(char *str, const char *fmt, va_list ap)  {
  int ret;
  FILE_X f;

  /* Dress the memory up as a file that is being written (0x0008) and is text in memory (0x0200), with room for
     0x7FFFFFFF bytes (the largest count there is, so it never fills), and let the file printing routine do the work.
     Then add the end mark (a 0 byte). */
  f._flags = 0x0008 | 0x0200;
  f._bf_base = f._p = (unsigned char *) str;
  f._bf_size = f._w = 0x7FFFFFFF;
  f._data = _impure_ptr;
  ret = vfprintf (&f, fmt, ap);
  *f._p = 0;
  return ret;
}

/* As vsprintf, for a given working record of the C library. In: `ptr`, the record; `str`; `fmt`; `ap`. Out: how many
   characters were written.
   Name: newlib's own name, as Syphon Filter's decomp has it.
   The C library's vsprintf (Libc_Vsprintf, above) calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_12DD18.c vsprintf_r
int vsprintf_r(reent_X *ptr, char *str, const char *fmt, va_list ap)  {
  int ret;
  FILE_X f;

  /* The same as Libc_Vsprintf, with the given working record. */
  f._flags = 0x0008 | 0x0200;
  f._bf_base = f._p = (unsigned char *) str;
  f._bf_size = f._w = 0x7FFFFFFF;
  f._data = ptr;
  ret = vfprintf (&f, fmt, ap);
  *f._p = 0;
  return ret;
}

extern int errno;

extern int Libc_Write(int fd, void* buf, unsigned int cnt);

extern struct reent_0012EB58 { int _errno; };

// src: SYPHON src/lib/libc/libc_12DD18.c Newlib_WriteR
long Newlib_WriteR(struct reent_0012EB58* ptr, int fd, void* buf, unsigned int cnt) __asm__("_write_r");

/* Writes to a file for the C library, and stores the system's error number in the library's working record if it
   failed (newlib's _write_r). Out: the bytes written, or -1. The C library's file writing calls it.
   Name: newlib's _write_r, the symbol the code is linked under; Newlib_WriteR is our C name for it.
   Games: Both games.
   Versions: Japanese. */
long Newlib_WriteR(struct reent_0012EB58* ptr, int fd, void* buf, unsigned int cnt)  {
    long ret;
    errno = 0;
    if ((ret = Libc_Write(fd, buf, cnt)) == -1 && errno != 0)
        ptr->_errno = errno;
    return ret;
}

extern void Newlib_Smakebuf(FILE_X* fp);

/* Gets a file ready for writing (newlib's __swsetup). In: `fp`. Out: 0, or -1 when the file may not be written. The
   C library's writing routines call it before the first write.
   Name: newlib's own name, as Syphon Filter's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_12DD18.c __swsetup
int __swsetup(register FILE_X * fp)  {
  CHECK_INIT (fp);
  /* A file not being written yet (no 0x0008): it must be open for both reading and writing (0x0010). If it is being
     read (0x0004), throw away anything read ahead and clear the reading and at-the-end marks (0x0004, 0x0020). Then
     mark it as being written. */
  if ((fp->_flags & 0x0008) == 0)
    {
      if ((fp->_flags & 0x0010) == 0)
	return -1;
      if (fp->_flags & 0x0004)
	{
	  if (HASUB (fp))
	    FREEUB (fp);
	  fp->_flags &= ~(0x0004 | 0x0020);
	  fp->_r = 0;
	  fp->_p = fp->_bf_base;
	}
      fp->_flags |= 0x0008;
    }
  /* Give it holding memory on first use. */
  if (fp->_bf_base == 0)
    Newlib_Smakebuf (fp);
  /* Set how much may be written before the memory is sent on: a file written a line at a time (0x0001) gets 0 and
     sends at each line end; a file with no holding memory (0x0002) gets 0; any other gets the whole memory. */
  if (fp->_flags & 0x0001)
    {
      fp->_w = 0;
      fp->_lbfsize = -fp->_bf_size;
    }
  else
    fp->_w = fp->_flags & 0x0002 ? 0 : fp->_bf_size;
  return 0;
}
