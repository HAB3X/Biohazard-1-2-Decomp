// cc: ee-gcc2.96 -O2 -G0 -fno-optimize-sibling-calls
/* FILE 2 ONLY | libraries > sony > dnas > donor_netdnas_f2.c */
/* Source: decompiled for this project from the game's code; no donor (God Hand's decomp only showed the shape).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* netdnas, File 2 only: two wrappers that nothing in the overlay's code calls directly. Each passes its arguments to one DNAS step and returns that step's result. */

int func_006B3250(int a0);
int func_006B3338(int a0, int a1);

/* Passes its one value straight on to func_006B3250 and returns that function's answer. What it stands for is not
   known.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine) in File 2. No call to it was found in
   the C or the disassembly yet, so what it does in the game is not known.
   Games: File 2 only.
   Versions: Japanese. */
int func_006B4CB8(int a0) {
    return func_006B3250(a0);
}

/* Passes its two values straight on to func_006B3338 and returns that function's answer. What it stands for is not
   known.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine) in File 2. No call to it was found in
   the C or the disassembly yet, so what it does in the game is not known.
   Games: File 2 only.
   Versions: Japanese. */
int func_006B4CD8(int a0, int a1) {
    return func_006B3338(a0, a1);
}
