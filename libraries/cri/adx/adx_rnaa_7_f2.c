// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_rnaa_7_f2.c */
/* CRI ADX player: a call with nothing behind it on the PS2.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

int func_0012C5B0(void);

/* Calls func_0012C5B0 (a function with no name yet), which only returns 0.
   No function in File 2 calls it by name, so the game never runs it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED3C (the same bytes as this function, under the donor's name)
void func_00132C88(void) {
    func_0012C5B0();
}
