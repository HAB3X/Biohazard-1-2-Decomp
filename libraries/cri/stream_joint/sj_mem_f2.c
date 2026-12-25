// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > sj_mem_f2.c */
/* CRI: a memory stream joint's error function, and PS2RNA_ClearBuf.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* A fixed-memory pipe's record. Only the parts this file uses are named; the pads are parts it does not touch, and the
   numbers on the right are each part's place in bytes from the record's start. */
typedef struct SjMem {
    char pad0[0x8];
    void *uuid;                         /* 0x08 */
    char padC[0x10];
    void (*errfunc)(void *obj, int code);   /* 0x1C */
    void *errobj;                       /* 0x20 */
} SjMem;

extern char D_002260C8[]; /* the message text; its address name stays so the build finds the text */

int scePrintf(const char *format, ...);

/* Sets the function a fixed-memory pipe calls on an error, and a value handed to it. No code calls it by name.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057B48 (the same bytes as this function, under the donor's name)
void SJMEM_EntryErrFunc(SjMem *sj, void (*func)(void *obj, int code), void *obj) {
    sj->errfunc = func;
    sj->errobj = obj;
}

/* Stands in for a sound-output call (PS2RNA_ClearBuf) that this console's output does not have: it only prints that
   for developers.
   Name: from the game's own text ("PS2RNA_ClearBuf: not implemented"); File 1's copy has the same name.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057D60 (the same bytes as this function, under the donor's name)
void PS2RNA_ClearBuf(void) {
    scePrintf(D_002260C8 /* "PS2RNA_ClearBuf: not implemented\n" */);
}
