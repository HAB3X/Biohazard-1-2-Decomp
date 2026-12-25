// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > mpeg video > mpv_CallErrFn_f2.c */
/* CRI MPV: reporting a decoding error.
   From a matched decomp.me scratch (decomp.me/scratch/uwijn).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef unsigned int Uint32;
typedef int Sint32;
typedef void (*MwErrorHandler)(void* obj, Sint32 error_code);

typedef struct {
    MwErrorHandler error_handler;
    void* obj;
    Sint32 error_code;
    Uint32 field_0xC;
    Uint32 field_0x10;
} MWERR_OBJ;

typedef MWERR_OBJ *MWERR;

/* File 2's copy of mpv_CallErrFn: reports a fault of the movie decoder by storing its error number in the error record
   (the place that keeps the last fault) and, when the number is not 0, running the error function the game set
   there, if any. Runs whenever the picture decoder records a fault (MPVERR_SetCode), while a movie plays. Faults
   only show on the debug console. In: `mwerr`, the error record; `error_code`, the number (see "error code" in
   libraries/README.md).
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME uwijn.c mpverr_SetCodeSub (the same bytes as this function, under the donor's name)
void mpv_CallErrFn(MWERR mwerr, Sint32 error_code) {
    mwerr->error_code = error_code;
    if (error_code && mwerr->error_handler) {
        mwerr->error_handler(mwerr->obj, error_code);
    }
}
