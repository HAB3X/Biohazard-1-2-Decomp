// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > skg_CallErrFunc_f2.c */
/* CRI ADX key module SKG (the sound decoder's copy): calling the error function. File 2's own copy of File 1's
   skg_CallErrFunc_f1.c.
   From Persona 4's decompilation (Raikaru/Persona4-Decompilation, used with the owner's permission):
   src/sce/rofs_state_8a80.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define skg_err_func D_001F1F40
#define skg_err_obj D_001F1F44

extern void (*skg_err_func)(void *obj, const char *msg);
extern void *skg_err_obj;

/* Hands a message from the key part (the part that makes keys for scrambled sound) to the error function the game
   stored, if there is one. Out: 0. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: P4 src/sce/rofs_state_8a80.c func_004f8aa0 (the same bytes as File 1's SKG_CallErrFunc)
int SKG_CallErrFunc(const char *msg) {
    if (skg_err_func != 0) {
        skg_err_func(skg_err_obj, msg);
    }
    return 0;
}
