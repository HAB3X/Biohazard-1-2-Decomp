// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/uwijn): uwijn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define mpverr_SetCodeSub mpv_CallErrFn

typedef unsigned int Uint32;

typedef int Sint32;

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED
#endif

typedef void (*MwErrorHandler)(void* obj, void* arg);

typedef struct {
    MwErrorHandler error_handler;
    void* obj;
    Sint32 error_code;
    Uint32 field_0xC;
    Uint32 field_0x10;
} MWERR_OBJ;

typedef MWERR_OBJ *MWERR;

// src: DECOMPME uwijn.c mpverr_SetCodeSub
void mpverr_SetCodeSub(MWERR mwerr, Sint32 error_code)  {
    mwerr->error_code = error_code;
    if (error_code && mwerr->error_handler) {
        mwerr->error_handler(mwerr->obj, error_code);
    }
}
