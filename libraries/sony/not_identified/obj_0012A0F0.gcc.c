// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_0012A0F0.gcc.c */
/* C library (newlib): flushing line-buffered files, the reentrant sbrk, and fopen.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0012A0F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int errno;
extern void *_impure_ptr;       /* the program's own record for the standard functions (its error number and the
                                   like) */

int fflush(void *fp);
int sbrk(int incr);
void *Newlib_FopenR(void *reent, const char *name, const char *mode);

/* Writes out the text a file is holding back, if the file is open for writing and set to send whole lines at a time
   ("line-buffered"). The standard functions (the C library) run it over every open file before they read typed
   input, so a question printed first really shows. In: `fp`, the file. Out: the result, or 0 when the
   file is not of that kind.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c lflush
int lflush(char *fp) {
    /* The file's switches (the two-byte word at byte 12): 1 "send whole lines" and 8 "open for writing"; both on. */
    if ((*(unsigned short *)(fp + 12) & 9) == 9) {
        return fflush(fp);
    }
    return 0;
}

/* Grows the standard functions' memory pool (sbrk in glue.c) and stores the error number if it failed. malloc calls it
   when the pool runs out. The body is newlib's _sbrk_r ("reentrant": each job keeps its own error number). In: `reent`,
   the asking job's own record, whose first word takes the error number; `incr`, how many bytes. Out: where the new part
   starts, or -1.
   Name: from Monster Hunter's symbol table.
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

/* Opens a file for the standard file functions. The body is the C library's fopen: it hands the program's own record
   (_impure_ptr) to Newlib_FopenR, which does the work. In: `name`; `mode`, such as "r"
   or "w". Out: the file, or 0.
   Called by file_ctrl.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c fopen
void *fopen(const char *name, const char *mode) {
    return Newlib_FopenR(_impure_ptr, name, mode);
}
