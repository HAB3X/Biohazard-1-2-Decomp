// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > htci_call_errfn_f2.c */
/* CRI HTCI host files: reporting an error.
   From a matched decomp.me scratch (decomp.me/scratch/zbeIC).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define NULL 0

typedef char Char8;

extern void (*htg_ci_err_func)(void*, const Char8*, void*);
extern void* htg_ci_err_obj;

/* Reports an error message of the "host" file device (it reads from a developer's computer in place of the disc) to the
   game's error function, the one htCiEntryErrFunc stored, if the game gave one. The host device's functions call it on
   each error.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME zbeIC.c dvci_call_errfn (the same bytes as this function, under the donor's name)
void htci_call_errfn(void* obj, const Char8* msg) {
    if (htg_ci_err_func != NULL) {
        htg_ci_err_func(htg_ci_err_obj, msg, obj);
    }
}
