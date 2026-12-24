// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_0012A0F0.gcc.c */
/* C library (newlib): flushing line-buffered files, the reentrant sbrk, and fopen.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0012A0F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int errno;
extern void *_impure_ptr;       /* the program's reent structure */

int fflush(void *fp);
int sbrk(int incr);
void *Newlib_FopenR(void *reent, const char *name, const char *mode);

/* Writes out the text a file is holding, if the file is open for writing and set to send whole lines. The C library
   runs it over every such file before reading from the keyboard. In: `fp`, the file. Out: the result, or 0 when the
   file is not of that kind.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c lflush
int lflush(char *fp) {
    if ((*(unsigned short *)(fp + 12) & 9) == 9) {
        return fflush(fp);
    }
    return 0;
}

/* Grows the C library's memory pool and stores the system's error number if it failed. The body is newlib's _sbrk_r.
   In: `reent`, the library's state; `incr`, how many bytes. Out: where the new part starts, or -1.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c _sbrk_r
int _sbrk_r(int *reent, int incr) {
    int ret;

    errno = 0;
    ret = sbrk(incr);
    if (ret == -1 && errno != 0) {
        *reent = errno;
    }
    return ret;
}

/* Opens a file for the C library's file functions. The body is the C library's fopen. In: `name`; `mode`, such as "r"
   or "w". Out: the file, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c fopen
void *fopen(const char *name, const char *mode) {
    return Newlib_FopenR(_impure_ptr, name, mode);
}
