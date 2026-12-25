// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_124F60.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_124F60.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Libc_Isatty isatty
#define Libc_Lseek lseek
#define Newlib_CleanupR _cleanup_r
#define Newlib_Sseek __sseek

extern int errno;

extern int Libc_Lseek(int fd, void* offset, unsigned int whence);

extern struct reent_00124F80 { int _errno; };

// src: SYPHON src/lib/libc/libc_124F60.c Newlib_LseekR
int Newlib_LseekR(struct reent_00124F80* ptr, int fd, void* offset, unsigned int whence) __asm__("_lseek_r");

/* Moves the position in a file for the C library, and stores the system's error number in the library's working record
   if it failed (newlib's _lseek_r). In: `ptr`, the working record; `fd`, the file; `offset`, how far to move;
   `whence`, where to count from (0 the start, 1 the present place, 2 the end). Out: the new position, or -1.
   (The types of `offset` and `whence` are the donor's; the bytes are the same.)
   Name: newlib's (_lseek_r in its source); Syphon Filter's decomp has the same code. The C library's file calls use it.
   Games: Both games.
   Versions: Japanese. */
int Newlib_LseekR(struct reent_00124F80* ptr, int fd, void* offset, unsigned int whence)  {
    int ret;
    /* Clear the error number, move, and copy any error into the working record. */
    errno = 0;
    if ((ret = Libc_Lseek(fd, offset, whence)) == -1 && errno != 0)
        ptr->_errno = errno;
    return ret;
}

typedef struct reent_X { char pad[0x3C]; void (*__cleanup)(void); } reent_X;

typedef struct { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; void* _read; void* _write; void* _seek; void* _close; unsigned char* _ub_base; int _ub_size; unsigned char* _up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1]; unsigned char* _lb_base; int _lb_size; int _blksize; int _offset; reent_X* _data; } FILE_X;

extern struct stat_X { short st_dev; unsigned short st_ino; unsigned int st_mode; char rest[0x68]; };

extern int Newlib_FstatR(reent_X* r, int fd, struct stat_X* st);

extern void* _malloc_r(reent_X* r, unsigned int n);

extern int Libc_Isatty(int fd);

extern long Newlib_Sseek();

extern void Newlib_CleanupR(void);

/* A file's mode marks (newlib's names, from its stdio.h): */
#define __SLBF 0x0001 /* written a line at a time */
#define __SNBF 0x0002 /* no holding memory */
#define __SMBF 0x0080 /* the holding memory came from the memory pool (malloc) */
#define __SOPT 0x0400 /* fit for the quick seek */
#define __SNPT 0x0800 /* not fit for the quick seek */
/* What kind of file st_mode says it is (newlib's sys/stat.h): */
#define S_IFMT 0170000  /* the kind bits */
#define S_IFCHR 0020000 /* a character device, such as a console screen */
#define S_IFREG 0100000 /* an ordinary file */

// src: SYPHON src/lib/libc/libc_124F60.c Newlib_Smakebuf
void Newlib_Smakebuf(register FILE_X *fp) __asm__("__smakebuf");

/* Gives a file its holding memory the first time it is read or written (newlib's __smakebuf). The file functions
   collect small reads and writes in this memory so the disc is used in larger pieces. In: `fp`, the file.
   Name: newlib's (__smakebuf in its source); Syphon Filter's decomp has the same code. The C library's read and
   write calls run it.
   Games: Both games.
   Versions: Japanese. */
void Newlib_Smakebuf(register FILE_X *fp)  {
  register unsigned int size, maybeConsole;
  register void *p;
  struct stat_X st;

  /* A file set to "no holding" uses the one byte inside its own record. */
  if (fp->_flags & __SNBF)
    {
      fp->_bf_base = fp->_p = fp->_nbuf;
      fp->_bf_size = 1;
      return;
    }
  /* Otherwise 1,024 bytes are used. An ordinary disc file with the library's own seek is marked as fit for the quick
     seek; anything else is marked as not. */
  if (fp->_file < 0 || Newlib_FstatR (fp->_data, fp->_file, &st) < 0)
    {
      maybeConsole = 0;
      size = 1024;
      fp->_flags |= __SNPT;
    }
  else
    {
      maybeConsole = (st.st_mode & S_IFMT) == S_IFCHR;
      size = 1024;
      if ((st.st_mode & S_IFMT) == S_IFREG && fp->_seek == Newlib_Sseek)
	{
	  fp->_flags |= __SOPT;
	  fp->_blksize = size;
	}
      else
	fp->_flags |= __SNPT;
    }
  /* Get the memory. If there is none, fall back to the one byte. */
  if ((p = _malloc_r (fp->_data, size)) == 0)
    {
      fp->_flags |= __SNBF;
      fp->_bf_base = fp->_p = fp->_nbuf;
      fp->_bf_size = 1;
    }
  else
    {
      /* With memory: make sure files are written out at exit, note the memory came from the pool, and mark a
         console as written a line at a time. */
      fp->_data->__cleanup = Newlib_CleanupR;
      fp->_flags |= __SMBF;
      fp->_bf_base = fp->_p = (unsigned char *) p;
      fp->_bf_size = size;
      if (maybeConsole && Libc_Isatty (fp->_file))
	fp->_flags |= __SLBF;
    }
}

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef D_00489738 /* merge_units */
