// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_123AE0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_123AE0.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define Newlib_Sclose __sclose
#define Newlib_Sfp __sfp
#define Newlib_Sread __sread
#define Newlib_Sseek __sseek
#define Newlib_Swrite __swrite
typedef struct { unsigned char *_base; int _size; } SBUF;
typedef struct {
    unsigned char *_p; int _r; int _w; short _flags; short _file; SBUF _bf; int _lbfsize;
    void *_cookie; int (*_read)(); int (*_write)(); int (*_seek)(); int (*_close)();
    SBUF _ub; unsigned char *_up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1];
    SBUF _lb; int _blksize; int _offset; void *_data;
} FILE;
extern int Newlib_Sflags(void *, const char *, int *);
extern FILE *Newlib_Sfp(void *);
extern int _open_r(void *, const char *, int, int);
extern int Newlib_Sread(), Newlib_Swrite(), Newlib_Sseek(), Newlib_Sclose();
extern int Libc_Fseek(FILE *, long, int);

/* Opens a file for the C library's file functions (newlib's _fopen_r, the worker behind fopen). In: `ptr`, the
   library's working record; `file`, the name; `mode`, such as "r" or "w". Out: the file record, or 0 on failure.
   Name: from Syphon Filter's decomp; newlib's own name is _fopen_r. In this game the online code's security library
   (SSL) opens files with fopen.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_123AE0.c Newlib_FopenR
FILE *Newlib_FopenR(void *ptr, const char *file, const char *mode) {
    register FILE *fp;
    register int f;
    int flags, oflags;

    /* Step 1. Turn the mode into flags, and find a free file record. */
    if ((flags = Newlib_Sflags(ptr, mode, &oflags)) == 0)
        return 0;
    if ((fp = Newlib_Sfp(ptr)) == 0)
        return 0;
    /* Step 2. Open the file with the system. On failure give the record back. */
    /* 0666: a new file may be read and written by everyone (the usual setting; the PS2 ignores it). */
    if ((f = _open_r(fp->_data, file, oflags, 0666)) < 0) {
        fp->_flags = 0;
        return 0;
    }
    /* Step 3. Fill in the record: the file number, the flags, and the library's own read, write, seek and close
       functions. */
    fp->_file = f;
    fp->_flags = flags;
    fp->_cookie = (void *)fp;
    fp->_read = Newlib_Sread;
    fp->_write = Newlib_Swrite;
    fp->_seek = Newlib_Sseek;
    fp->_close = Newlib_Sclose;
    /* Step 4. A file opened to add to (mark 0x100) starts at its end. */
    if (fp->_flags & 0x100)
        Libc_Fseek(fp, 0, 2);
    return fp;
}
