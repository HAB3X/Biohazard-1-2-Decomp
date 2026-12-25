// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > dvci_call_errfn_f2.c */
/* CRI DVCI disc files: reporting an error.
   From a matched decomp.me scratch (decomp.me/scratch/zbeIC).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define NULL 0

typedef char Char8;

extern void (*dvg_ci_err_func)(void*, const Char8*, void*);
extern void* dvg_ci_err_obj;

/* Hands an error message from the game disc device to the registered error function, if there is one. The disc device's
   functions call it on each error.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME zbeIC.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg) {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}
