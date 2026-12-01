// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_123330.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00489738 _impure_ptr

typedef struct A00123330 { struct A00123330 *_next; int _ind; void (*_fns[32])(void); } A00123330;
typedef struct { char p[0x3C]; void (*__cleanup)(void *); char q[0x108]; A00123330 *_atexit; } R00123330;
extern R00123330 *D_00489738;
extern void Newlib_SysExit_Thunk(int);

// src: SYPHON src/lib/libc/libc_123330.c Libc_Exit
void Libc_Exit(int code) {
    A00123330 *p;
    int n;
    for (p = D_00489738->_atexit; p; p = p->_next)
        for (n = p->_ind; --n >= 0;)
            (*p->_fns[n])();
    if (D_00489738->__cleanup) (*D_00489738->__cleanup)(D_00489738);
    Newlib_SysExit_Thunk(code);
}

typedef struct reent_X { char pad[0x38]; int __sdidinit; void (*__cleanup)(void); } reent_X;
typedef struct { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; void* _read; void* _write; void* _seek; int (*_close)(void*); unsigned char* _ub_base; int _ub_size; unsigned char* _up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1]; unsigned char* _lb_base; int _lb_size; int _blksize; int _offset; reent_X* _data; } FILE_X;
#if 0 /* merge_units */
extern reent_X* D_00489738;
#endif /* merge_units */
#define D_00489738 (*(reent_X **)&D_00489738) /* merge_units */

extern void __sinit(reent_X* r);
extern void _free_r(reent_X* r, void* p);
#define CHECK_INIT(fp) do { if ((fp)->_data == 0) (fp)->_data = D_00489738; if (!(fp)->_data->__sdidinit) __sinit ((fp)->_data); } while (0)
#define HASUB(fp) ((fp)->_ub_base != 0)
#define FREEUB(fp) { if ((fp)->_ub_base != (fp)->_ubuf) _free_r((fp)->_data, (char *)(fp)->_ub_base); (fp)->_ub_base = 0; }
#define HASLB(fp) ((fp)->_lb_base != 0)
#define FREELB(fp) { _free_r((fp)->_data, (char *)(fp)->_lb_base); (fp)->_lb_base = 0; }
extern int fflush(FILE_X* fp);
int Libc_Fclose(FILE_X * fp);
#undef D_00489738 /* merge_units */

