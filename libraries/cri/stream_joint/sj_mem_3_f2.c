// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > sj_mem_3_f2.c */
/* CRI PS2RNA sound output: PS2RNA_SetTotalNumSmpl.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern char D_00226230[];

int scePrintf(const char *format, ...);

/* Stands in for a sound-output call (PS2RNA_SetTotalNumSmpl) that this console's output does not have: it only prints
   that for developers.
   No code calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057D60 (the same bytes as this function, under the donor's name)
void func_0013EE40(void) {
    scePrintf(D_00226230 /* "PS2RNA_SetTotalNumSmpl: not implemented\n" */);
}
