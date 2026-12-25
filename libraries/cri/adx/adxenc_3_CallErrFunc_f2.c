// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxenc_3_CallErrFunc_f2.c */
/* CRI ADX key module ADXKEY (the sound encoder's copy): calling the error function. File 2's own copy of
   ADXKEY_CallErrFunc in adxenc_1.c.
   From Persona 4's decompilation (Raikaru/Persona4-Decompilation, used with the owner's permission):
   src/sce/rofs_state_8a80.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define adxkey_err_func D_001FED4C
#define adxkey_err_obj D_001FED50

extern void (*adxkey_err_func)(void *obj, const char *msg);
extern void *adxkey_err_obj;

/* Hands a message from the key module to the error function the game stored, if there is one. Out: 0.
   No code in File 2 calls it.
   Name: from File 1's copy, which has the same code (ADXKEY_CallErrFunc in adxenc_1.c, from Digimon World 4's decomp).
   Games: File 2 only.
   Versions: Japanese. */
// src: P4 src/sce/rofs_state_8a80.c (a function not named there; the same bytes as File 1's ADXKEY_CallErrFunc)
int ADXKEY_CallErrFunc(const char *msg) {
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}
