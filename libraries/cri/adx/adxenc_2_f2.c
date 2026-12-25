// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxenc_2_f2.c */
/* CRI ADX key module ADXKEY (the sound encoder's copy): a function that does nothing, and storing the error function.
   File 2's own copies of File 1's ADXKEY_NopFunc (not_identified/obj_0014AAA0.gcc.c) and ADXKEY_EntryErrFunc
   (adx/adxenc_1.c), under File 1's names.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define adxkey_err_func D_001FED4C
#define adxkey_err_obj D_001FED50

/* Does nothing. Out: 0.
   No code in File 2 calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_NopFunc (the same bytes as File 1's)
int ADXKEY_NopFunc(void) {
    return 0;
}

extern void (*adxkey_err_func)(void *obj, const char *msg);
extern void *adxkey_err_obj;

/* Stores the function the key part reports errors to, and a value handed to it. Out: 0.
   No code in File 2 calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_EntryErrFunc
int ADXKEY_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj) {
    adxkey_err_func = func;
    adxkey_err_obj = obj;
    return 0;
}
