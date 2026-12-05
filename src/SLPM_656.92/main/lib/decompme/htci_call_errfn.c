// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/zbeIC): zbeIC.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define dvci_call_errfn htci_call_errfn
#define dvg_ci_err_func htg_ci_err_func
#define dvg_ci_err_obj htg_ci_err_obj
#define NULL 0

typedef char Char8;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern void (*dvg_ci_err_func)(void*, const Char8*, void*);

extern void* dvg_ci_err_obj;

// src: DECOMPME zbeIC.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg)  {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}
