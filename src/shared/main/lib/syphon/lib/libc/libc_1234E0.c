// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_1234E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

extern struct __sbuf { unsigned char *_base; int _size; };
typedef struct __sFILE {
    unsigned char *_p; int _r; int _w; short _flags; short _file;
    struct __sbuf _bf; int _lbfsize; void *_cookie;
    int (*_read)(void *, char *, int); int (*_write)(void *, const char *, int);
    int (*_seek)(void *, int, int); int (*_close)(void *);
    struct __sbuf _ub; unsigned char *_up; int _ur;
    unsigned char _ubuf[3]; unsigned char _nbuf[1];
    struct __sbuf _lb; int _blksize; int _offset; struct _reent *_data;
} FILE;
extern struct _glue { struct _glue *_next; int _niobs; FILE *_iobs; };
extern struct _reent { int _errno; char p0[0x34]; int __sdidinit; char p1[0x1D8 - 0x3C]; struct _glue __sglue; };
extern struct _reent *D_00489738;
extern void __sinit(struct _reent *);
extern int Newlib_Fwalk(struct _reent *, int (*)(FILE *));
int fflush(FILE *fp);

typedef struct { unsigned char *_p; int _r; } FILE_001235F8;
extern int __srefill(FILE_001235F8 *);
extern void *Libc_Memchr(const void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);

// src: SYPHON src/lib/libc/libc_1234E0.c Libc_Fgets
char *Libc_Fgets(char *buf, int n, FILE_001235F8 *fp) {
    unsigned int len;
    char *s;
    unsigned char *p, *t;

    if (n < 2)
        return 0;

    s = buf;
    n--;
    do {
        if ((len = fp->_r) <= 0) {
            if (__srefill(fp)) {
                if (s == buf)
                    return 0;
                break;
            }
            len = fp->_r;
        }
        p = fp->_p;
        if (len > n)
            len = n;
        t = (unsigned char *)Libc_Memchr((void *)p, '\n', len);
        if (t != 0) {
            len = ++t - p;
            fp->_r -= len;
            fp->_p = t;
            (void)memcpy((void *)s, (void *)p, len);
            s[len] = 0;
            return buf;
        }
        fp->_r -= len;
        fp->_p += len;
        (void)memcpy((void *)s, (void *)p, len);
        s += len;
    } while ((n -= len) != 0);
    *s = 0;
    return buf;
}

extern int Newlib_Sread();
extern int Newlib_Swrite();
extern int Newlib_Sseek();
extern int Newlib_Sclose();
typedef struct { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; void* _read; void* _write; void* _seek; void* _close; char pad[0x24]; void* _data; } FILE_00123730;
void Newlib_Std(FILE_00123730* ptr, int flags, int file, void* data);

extern void* _malloc_r(void* d, unsigned int n);
extern void* memset(void* p, int c, unsigned int n);
extern struct glue_00123790 { struct glue_00123790* _next; int _niobs; void* _iobs; };
struct glue_00123790* Newlib_Sfmoreglue(void* d, int n);

#if 0 /* merge_units */
extern struct _glue *Newlib_Sfmoreglue(struct _reent *, int);
#endif /* merge_units */
#define Newlib_Sfmoreglue(a0, a1) ((struct _glue *)Newlib_Sfmoreglue((void *)(a0), (a1))) /* merge_units */

FILE *Newlib_Sfp(struct _reent *d);
#undef Newlib_Sfmoreglue /* merge_units */

