// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > skg_CallErrFunc_f1.c */
/* CRI ADX key module SKG, the copy the sound decoder (ADXB) uses; the copy for the sound encoder (ADXSJE) is ADXKEY, in
   adxenc_1.c. Here: calling the error function. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the
   author's permission): src/cri/skg.c. The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define skg_err_func D_001EDEC0
#define skg_err_obj D_001EDEC4

extern void (*skg_err_func)(void *obj, const char *msg);
extern void *skg_err_obj;

/* Hands a message from the key part (the part that makes keys for scrambled sound) to the error function the game
   stored, if there is one. Out: 0. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_CallErrFunc
int SKG_CallErrFunc(const char *msg) {
    if (skg_err_func != 0) {
        skg_err_func(skg_err_obj, msg);
    }
    return 0;
}
