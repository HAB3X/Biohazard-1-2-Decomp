// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > sj_mem_f2.c */
/* CRI: a memory stream joint's error function, and PS2RNA_ClearBuf.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct SjMem {
    char pad0[0x8];
    void *uuid;                         /* 0x08 */
    char padC[0x10];
    void (*errfunc)(void *obj, int code);   /* 0x1C */
    void *errobj;                       /* 0x20 */
} SjMem;

extern char D_002260C8[];

int scePrintf(const char *format, ...);

/* Sets the function a fixed-memory pipe calls on an error, and a value handed to it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057B48 (the same bytes as this function, under the donor's name)
void SJMEM_EntryErrFunc(SjMem *sj, void (*func)(void *obj, int code), void *obj) {
    sj->errfunc = func;
    sj->errobj = obj;
}

/* Stands in for a sound-output call (PS2RNA_ClearBuf) that this console's output does not have: it only prints that
   for developers.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057D60 (the same bytes as this function, under the donor's name)
void func_0013E920(void) {
    scePrintf(D_002260C8 /* "PS2RNA_ClearBuf: not implemented\n" */);
}
