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

/* Stores an error number in an error record and, when it is not 0, calls the record's error function, if one is set.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME uwijn.c mpverr_SetCodeSub
void mpv_CallErrFn(MWERR mwerr, Sint32 error_code) {
    mwerr->error_code = error_code;
    if (error_code && mwerr->error_handler) {
        mwerr->error_handler(mwerr->obj, error_code);
    }
}
