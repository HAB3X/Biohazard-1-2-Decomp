// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_124058.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_124058.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Newlib_Smakebuf __smakebuf
#define Newlib_Sseek __sseek

extern struct _reent { int _errno; char p[0x34]; int __sdidinit; };

typedef long fpos_t;

typedef struct { unsigned char *_base; int _size; } SBUF;

typedef struct {
    unsigned char *_p; int _r; int _w; short _flags; short _file; SBUF _bf; int _lbfsize;
    void *_cookie; int (*_read)(); int (*_write)(); fpos_t (*_seek)(void *, fpos_t, int); int (*_close)();
    SBUF _ub; unsigned char *_up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1];
    SBUF _lb; int _blksize; int _offset; struct _reent *_data;
} FILE;

extern struct stat { int st_dev; unsigned int st_mode; int a, b; long st_size; char rest[0x50]; };

extern struct _reent *_impure_ptr;

extern void __sinit(struct _reent *);

extern int fflush(FILE *);

extern void Newlib_Smakebuf(FILE *);

extern int Newlib_FstatR(struct _reent *, int, struct stat *);

extern void _free_r(struct _reent *, void *);

extern int __srefill(FILE *);

extern fpos_t Newlib_Sseek(void *, fpos_t, int);

#define POS_ERR (-(fpos_t)1)
#define CHECK_INIT(fp) do { if ((fp)->_data == 0) (fp)->_data = _impure_ptr; if (!(fp)->_data->__sdidinit) __sinit((fp)->_data); } while (0)
#define HASUB(fp) ((fp)->_ub._base != 0)
#define FREEUB(fp) { if ((fp)->_ub._base != (fp)->_ubuf) _free_r(fp->_data, (char *)(fp)->_ub._base); (fp)->_ub._base = 0; }

/* Moves the read/write position in a file (the C library's fseek). When the new position lies inside what is already
   read into memory, only the pointers move and nothing is read from the disc. In: `fp`, the file; `offset`; `whence`,
   what the offset counts from: 0 the start, 1 the present position, 2 the end. Out: 0, or -1 on failure.
   Step map: 1 checks; 2 turn "from here" into "from the start"; 3 can the quick way be used; 4 where is the target; 5
   is it inside the read-ahead; 6 otherwise move to the start of the 1,024-byte block that holds it and read on; 7
   the plain way.
   The file record's marks (newlib's names): 0x4 reading, 0x8 writing, 0x10 both, 0x2 no holding memory, 0x20 end of
   file reached, 0x100 always add at the end, 0x400 the quick way checked and allowed, 0x800 the quick way not
   allowed, 0x1000 the position is known, 0x2000 the holding memory was changed by the program. In a file's details,
   0170000 picks out the kind of file and 0100000 is an ordinary file. Error 29: the file cannot move; 22: bad value.
   "Read-ahead": the part of the file already read into memory.
   Name: from Syphon Filter's decomp; the C library's name is fseek. The online code's security library (SSL) moves
   within its files with it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_124058.c Libc_Fseek
int Libc_Fseek(register FILE *fp, long offset, int whence)  {
    struct _reent *ptr;
    fpos_t (*seekfn)(void *, fpos_t, int);
    fpos_t target, curoff;
    unsigned int n;
    struct stat st;
    int havepos;

    /* Step 1. A file being added to has its pending writes sent first. A file that cannot seek gives error 29. */
    CHECK_INIT(fp);
    ptr = fp->_data;
    if (fp->_flags & 0x100 && fp->_flags & 0x8)
        fflush(fp);
    if ((seekfn = fp->_seek) == 0) {
        ptr->_errno = 29;
        return -1;
    }
    /* Step 2. An offset from the present position is turned into one from the start. The true position allows for what
       is read ahead or waiting to be written. */
    switch (whence) {
    case 1:
        fflush(fp);
        if (fp->_flags & 0x1000)
            curoff = fp->_offset;
        else {
            curoff = (*seekfn)(fp->_cookie, (fpos_t)0, 1);
            if (curoff == -1L)
                return -1;
        }
        if (fp->_flags & 0x4) {
            curoff -= fp->_r;
            if (HASUB(fp))
                curoff -= fp->_ur;
        } else if (fp->_flags & 0x8 && fp->_p != 0)
            curoff += fp->_p - fp->_bf._base;
        offset += curoff;
        whence = 0;
        havepos = 1;
        break;
    case 0:
    case 2:
        havepos = 0;
        break;
    default:
        ptr->_errno = 22;
        return -1;
    }

    /* Step 3. The quick way needs holding memory, a file open for reading only, and an ordinary disc file. Otherwise
       use the plain way. */
    if (fp->_bf._base == 0)
        Newlib_Smakebuf(fp);
    if (fp->_flags & (0x8 | 0x10 | 0x2 | 0x800))
        goto dumb;
    if ((fp->_flags & 0x400) == 0) {
        if (seekfn != Newlib_Sseek
            || fp->_file < 0
            || Newlib_FstatR(ptr, fp->_file, &st)
            || (st.st_mode & 0170000) != 0100000) {
            fp->_flags |= 0x800;
            goto dumb;
        }
        fp->_blksize = 1024;
        fp->_flags |= 0x400;
    }

    /* Step 4. The target position, counted from the start; from the end needs the file's size. */
    if (whence == 0)
        target = offset;
    else {
        if (Newlib_FstatR(ptr, fp->_file, &st))
            goto dumb;
        target = st.st_size + offset;
    }

    /* Step 5. Work out which stretch of the file the read-ahead holds. */
    if (!havepos) {
        if (fp->_flags & 0x1000)
            curoff = fp->_offset;
        else {
            curoff = (*seekfn)(fp->_cookie, 0L, 1);
            if (curoff == POS_ERR)
                goto dumb;
        }
        curoff -= fp->_r;
        if (HASUB(fp))
            curoff -= fp->_ur;
    }

    if (HASUB(fp)) {
        curoff += fp->_r;
        n = fp->_up - fp->_bf._base;
        curoff -= n;
        n += fp->_ur;
    } else {
        n = fp->_p - fp->_bf._base;
        curoff -= n;
        n += fp->_r;
    }

    /* The target is inside it: move the pointers and finish. */
    if ((fp->_flags & 0x2000) == 0 &&
        target >= curoff && target < curoff + n) {
        register int o = target - curoff;

        fp->_p = fp->_bf._base + o;
        fp->_r = n - o;
        if (HASUB(fp))
            FREEUB(fp);
        fp->_flags &= ~0x20;
        return 0;
    }

    /* Step 6. Seek to the start of the 1,024-byte block that holds the target, read that block, and step forward to
       the target. */
    curoff = target & ~(fp->_blksize - 1);
    if ((*seekfn)(fp->_cookie, curoff, 0) == POS_ERR)
        goto dumb;
    fp->_r = 0;
    if (HASUB(fp))
        FREEUB(fp);
    fp->_flags &= ~0x20;
    n = target - curoff;
    if (n) {
        if (__srefill(fp) || fp->_r < n)
            goto dumb;
        fp->_p += n;
        fp->_r -= n;
    }
    return 0;

/* Step 7. The plain way: send pending writes, ask the system to seek, and empty the read-ahead. */
dumb:
    if (fflush(fp) || (*seekfn)(fp->_cookie, offset, whence) == POS_ERR)
        return -1;
    if (HASUB(fp))
        FREEUB(fp);
    fp->_p = fp->_bf._base;
    fp->_r = 0;
    fp->_flags &= ~0x20;
    return 0;
}
