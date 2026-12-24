// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0014FAE0.gcc_o1_1_f1.c */
/* CRI ADX stream decoder: its block length.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0014FAE0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int ADXB_GetBlkLen(int adxb);

/* Gives a detail of the sound an ADX decoder is working on, by asking its unpacker through ADXB_GetBlkLen: in this
   copy, the sound values in one block.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0014FAE0.gcc_o1.c func_0014FC30 (the same bytes as this function, under the donor's name)
int ADXSJD_GetBlkLen(char *sjd) {
    return ADXB_GetBlkLen(*(int *)(sjd + 4));
}
