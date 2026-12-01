// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_12DD18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00489738 _impure_ptr
#define D_0058805C errno
#define Libc_Write write
#define Newlib_Smakebuf __smakebuf
typedef unsigned int size_t;
typedef int wchar_t;
typedef __builtin_va_list va_list;
#define va_arg __builtin_va_arg
#define NULL 0
#define EOF (-1)
#define _CONST const
#define _PTR void *
#define _POINTER_INT long
#define _CAST_VOID (void)
#define _LONG_DOUBLE long double
#define CHAR_BIT 8

extern struct _reent;
extern struct __sbuf { unsigned char *_base; int _size; };
typedef struct __sFILE {
    unsigned char *_p; int _r; int _w; short _flags; short _file; struct __sbuf _bf; int _lbfsize;
    void *_cookie; int (*_read)(); int (*_write)(); int (*_seek)(); int (*_close)();
    struct __sbuf _ub; unsigned char *_up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1];
    struct __sbuf _lb; int _blksize; int _offset; struct _reent *_data;
} FILE;

extern const char D_00499C70[];
#define _ctype_ D_00499C70
#define _U 01
#define _S 010
#define isupper(c) ((_ctype_+1)[(unsigned)(c)]&_U)
#define isspace(c) ((_ctype_+1)[(unsigned)(c)]&_S)

extern int __srefill(FILE *);
extern int ungetc(int, FILE *);
extern size_t fread(void *, size_t, size_t, FILE *);
extern long atol(const char *);
extern double atof(const char *);
extern long strtol(const char *, char **, int);
extern unsigned long strtoul(const char *, char **, int);
extern int sprintf(char *, const char *, ...);

#define MAXEXP		308
#define MAXFRACT	39
#define	BUF	(MAXEXP+MAXFRACT+3)
#define MAX_LONG_LEN ((CHAR_BIT * sizeof (long)  - 1) * 4 / 13 + 2)

#define	LONG		0x01
#define	LONGDBL		0x02
#define	SHORT		0x04
#define	SUPPRESS	0x08
#define	POINTER		0x10
#define	NOSKIP		0x20

#define	SIGNOK		0x40
#define	NDIGITS		0x80

#define	DPTOK		0x100
#define	EXPOK		0x200

#define	PFXOK		0x100
#define	NZDIGITS	0x200

#define	CT_CHAR		0
#define	CT_CCL		1
#define	CT_STRING	2
#define	CT_INT		3
#define	CT_FLOAT	4

#define u_char char
#define u_long unsigned long

u_char *__sccl ();

#define BufferEmpty (fp->_r <= 0 && __srefill(fp))

int
__svfscanf ();

char *__sccl(register char *tab, register char *fmt);

typedef struct reent_X { char pad[0x38]; int __sdidinit; void (*__cleanup)(void); } reent_X;
typedef struct { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; void* _read; void* _write; void* _seek; int (*_close)(void*); unsigned char* _ub_base; int _ub_size; unsigned char* _up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1]; unsigned char* _lb_base; int _lb_size; int _blksize; int _offset; reent_X* _data; } FILE_X;
extern reent_X* D_00489738;
extern void __sinit(reent_X* r);
extern void _free_r(reent_X* r, void* p);
#define CHECK_INIT(fp) do { if ((fp)->_data == 0) (fp)->_data = D_00489738; if (!(fp)->_data->__sdidinit) __sinit ((fp)->_data); } while (0)
#define HASUB(fp) ((fp)->_ub_base != 0)
#define FREEUB(fp) { if ((fp)->_ub_base != (fp)->_ubuf) _free_r((fp)->_data, (char *)(fp)->_ub_base); (fp)->_ub_base = 0; }
#define HASLB(fp) ((fp)->_lb_base != 0)
#define FREELB(fp) { _free_r((fp)->_data, (char *)(fp)->_lb_base); (fp)->_lb_base = 0; }
extern int vfprintf(FILE_X* fp, const char* fmt, va_list ap);

// src: SYPHON src/lib/libc/libc_12DD18.c Libc_Vsprintf
int Libc_Vsprintf(char *str, const char *fmt, va_list ap) __asm__("vsprintf");
int Libc_Vsprintf(char *str, const char *fmt, va_list ap) {
  int ret;
  FILE_X f;

  f._flags = 0x0008 | 0x0200;
  f._bf_base = f._p = (unsigned char *) str;
  f._bf_size = f._w = 0x7FFFFFFF;
  f._data = D_00489738;
  ret = vfprintf (&f, fmt, ap);
  *f._p = 0;
  return ret;
}


/* merge_units: end func_0012EAA8 */

/* merge_units: begin func_0012EB00 */
// src: SYPHON src/lib/libc/libc_12DD18.c Newlib_VsprintfR
int Newlib_VsprintfR(reent_X *ptr, char *str, const char *fmt, va_list ap) {
  int ret;
  FILE_X f;

  f._flags = 0x0008 | 0x0200;
  f._bf_base = f._p = (unsigned char *) str;
  f._bf_size = f._w = 0x7FFFFFFF;
  f._data = ptr;
  ret = vfprintf (&f, fmt, ap);
  *f._p = 0;
  return ret;
}

extern int D_0058805C;
extern int Libc_Write(int fd, void* buf, unsigned int cnt);
extern struct reent_0012EB58 { int _errno; };

// src: SYPHON src/lib/libc/libc_12DD18.c Newlib_WriteR
long Newlib_WriteR(struct reent_0012EB58* ptr, int fd, void* buf, unsigned int cnt) __asm__("_write_r");
long Newlib_WriteR(struct reent_0012EB58* ptr, int fd, void* buf, unsigned int cnt) {
    long ret;
    D_0058805C = 0;
    if ((ret = Libc_Write(fd, buf, cnt)) == -1 && D_0058805C != 0)
        ptr->_errno = D_0058805C;
    return ret;
}

extern void Newlib_Smakebuf(FILE_X* fp);

// src: SYPHON src/lib/libc/libc_12DD18.c __swsetup
int __swsetup(register FILE_X * fp) {
  CHECK_INIT (fp);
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
  if (fp->_bf_base == 0)
    Newlib_Smakebuf (fp);
  if (fp->_flags & 0x0001)
    {
      fp->_w = 0;
      fp->_lbfsize = -fp->_bf_size;
    }
  else
    fp->_w = fp->_flags & 0x0002 ? 0 : fp->_bf_size;
  return 0;
}

