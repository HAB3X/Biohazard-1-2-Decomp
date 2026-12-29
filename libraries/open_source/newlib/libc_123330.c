// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_123330.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_123330.c.
   The functions below compile to the same bytes as Outbreak's. Their names are the ones Outbreak's lists use. The donor
   file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md. */


typedef struct A00123330 { struct A00123330 *_next; int _ind; void (*_fns[32])(void); } A00123330;

typedef struct { char p[0x3C]; void (*__cleanup)(void *); char q[0x108]; A00123330 *_atexit; } R00123330;

extern R00123330 *_impure_ptr;

extern void Newlib_SysExit_Thunk(int);

/* Ends the program in an orderly way (the C library's exit): runs the functions registered to run at exit, last
   registered first; writes out open files; then stops. In: `code`, the result to report.
   Name: from Syphon Filter's decomp; the C library's name is exit. The program's first code (_start) calls it when main
   returns. */
// src: SYPHON src/lib/libc/libc_123330.c Libc_Exit
void Libc_Exit(int code)  {
    A00123330 *p;
    int n;
    for (p = _impure_ptr->_atexit; p; p = p->_next)
        for (n = p->_ind; --n >= 0;)
            (*p->_fns[n])();
    if (_impure_ptr->__cleanup) (*_impure_ptr->__cleanup)(_impure_ptr);
    Newlib_SysExit_Thunk(code);
}
