// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0014FAE0.gcc_o1_1_f1.c */
/* CRI ADX stream decoder: its block length.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0014FAE0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_0014AAE8 ADXB_GetBlkLen
#define func_0014FC30 ADXSJD_GetBlkLen

int func_0014AAE8(int adxb);

/* Gives a detail of the sound an ADX decoder is working on, by asking its unpacker through func_0014AAE8: in this
   copy, the sound values in one block.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0014FAE0.gcc_o1.c func_0014FC30
int func_0014FC30(char *sjd) {
    return func_0014AAE8(*(int *)(sjd + 4));
}
