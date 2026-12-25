// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > skg_f2.c */
/* CRI ADX key module SKG, the copy the sound decoder (ADXB) uses; the copy for the sound encoder (ADXSJE) is ADXKEY, in
   adxenc_1.c. Here: a function that does nothing, and storing the error function. The same code as File 1's
   skg_NopFunc_f1.c and skg_EntryErrFunc_f1.c, under the same names. From Digimon World 4's decomp
   (crashbashash/DW4_Decomp, used with the author's permission): src/cri/skg.c. The words these comments use are
   explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define skg_err_func D_001F1F40
#define skg_err_obj D_001F1F44

/* Does nothing. Out: 0. CRI's key part keeps it as a do-nothing function; no code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_NopFunc
int SKG_NopFunc(void) {
    return 0;
}

extern void (*skg_err_func)(void *obj, const char *msg);
extern void *skg_err_obj;

/* Stores the function the key part (the part that makes keys for scrambled sound) reports errors to, and a value handed
   to it. Out: 0. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_EntryErrFunc
int SKG_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj) {
    skg_err_func = func;
    skg_err_obj = obj;
    return 0;
}
