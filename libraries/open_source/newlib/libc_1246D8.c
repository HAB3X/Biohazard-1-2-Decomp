// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_1246D8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_1246D8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


typedef struct reent_X { int _errno; char pad[0x34]; int __sdidinit; void (*__cleanup)(void); } reent_X;

typedef struct { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; int (*_read)(void*, char*, int); void* _write; long (*_seek)(void*, long, int); int (*_close)(void*); unsigned char* _ub_base; int _ub_size; unsigned char* _up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1]; unsigned char* _lb_base; int _lb_size; int _blksize; int _offset; reent_X* _data; } FILE_X;

extern reent_X* _impure_ptr;

extern void __sinit(reent_X* r);

extern int fflush(FILE_X* fp);

#define CHECK_INIT(fp) do { if ((fp)->_data == 0) (fp)->_data = _impure_ptr; if (!(fp)->_data->__sdidinit) __sinit ((fp)->_data); } while (0)
#define HASUB(fp) ((fp)->_ub_base != 0)

/* Gives the current read/write position in a file (the C library's ftell). In: `fp`. Out: the position in bytes from
   the start, or -1 on failure.
   Name: worked out from what it does (the C library's name for it is ftell).
   The online code's security library (SSL) asks for the position with it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_1246D8.c Libc_Ftell
long Libc_Ftell(register FILE_X * fp)  {
  long pos;

  CHECK_INIT (fp);

  /* A file that cannot move its position gives error 29 (ESPIPE in newlib: "this file cannot seek"). */
  if (fp->_seek == 0)
    {
      fp->_data->_errno = 29;
      return -1L;
    }

  /* Send pending writes, then take the system's position: the one the file record remembers when its mark 0x1000
     (newlib's __SOFF, "position known") is set, else ask the system (seek 0 bytes from where it is, mode 1). */
  fflush (fp);
  if (fp->_flags & 0x1000)
    pos = fp->_offset;
  else
    {
      pos = (*fp->_seek) (fp->_cookie, (long) 0, 1);
      if (pos == -1L)
	return pos;
    }
  /* Correct it: when reading (mark 0x0004), the system is ahead by what is read but not yet used; when writing (mark
     0x0008), behind by what is waiting to be written. */
  if (fp->_flags & 0x0004)
    {
      pos -= fp->_r;
      if (HASUB (fp))
	pos -= fp->_ur;
    }
  else if (fp->_flags & 0x0008 && fp->_p != 0)
    {
      pos += fp->_p - fp->_bf_base;
    }

  return pos;
}

typedef struct { unsigned char *_base; int _size; } SBUF;

typedef struct {
    unsigned char *_p; int _r; int _w; short _flags; short _file; SBUF _bf; int _lbfsize;
    void *_cookie; int (*_read)(); int (*_write)(void *, const char *, int); int (*_seek)(); int (*_close)();
} FILE;

#if 0 /* merge_units */

extern int fflush(FILE *);

#endif /* merge_units */
#define fflush(a0) (fflush((FILE_X *)(a0))) /* merge_units */
#undef fflush /* merge_units */

typedef struct { char p[0xC]; short _flags; char q[0x4A]; } F00124BC0;

typedef struct G00124BC0 { struct G00124BC0 *_next; int _niobs; F00124BC0 *_iobs; } G00124BC0;

// src: SYPHON src/lib/libc/libc_1246D8.c Newlib_Fwalk
int Newlib_Fwalk(char *ptr, int (*function)(F00124BC0 *)) __asm__("_fwalk");

/* Calls a function on every open file of the C library (newlib's _fwalk). It is how all files are written out when the
   program ends. In: `ptr`, the library's working record; `function`. Out: all the function's results combined.
   Name: newlib's _fwalk (the symbol it is linked under); Newlib_Fwalk is our C name for it.
   Games: Both games.
   Versions: Japanese. */
int Newlib_Fwalk(char *ptr, int (*function)(F00124BC0 *))  {
    F00124BC0 *fp;
    int n, ret = 0;
    G00124BC0 *g;
    /* The open-file lists start at byte 0x1D8 of the working record (newlib's __sglue); each list holds a row of
       file records, and a record with no marks (flags 0) is not open. */
    for (g = (G00124BC0 *)(ptr + 0x1D8); g != 0; g = g->_next)
        for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++)
            if (fp->_flags != 0) ret |= (*function)(fp);
    return ret;
}
