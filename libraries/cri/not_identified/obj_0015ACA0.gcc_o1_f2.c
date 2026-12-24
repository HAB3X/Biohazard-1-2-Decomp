// cc: ee-gcc2.96 -O1 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_0015ACA0.gcc_o1_f2.c */
/* File 2's memory card library (libmc2): the card's page and block sizes.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

int func_001878A0(int port, void *info);

/* Reads a memory card's sizes, by passing straight on to func_001878A0. In: `port`, the slot; `info`, where to put
   them. Out: 0 when the card does not answer.
   Games: File 2 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c func_0015ACD0 (the same bytes as this function, under the donor's name)
int func_00186B30(int port, void *info) {
    int result;
    result = func_001878A0(port, info);
    return result;
}
