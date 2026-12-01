// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhook.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define mpvhook_fn_Create time_func
#define mpvhook_fn_IsDecodable D_007186C0

#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvhook.h"

int mpvhook_IsInstalled(void);

char *mpvhook_GetVersionStr(void);


// src: DW4 src/cri/mpvhook.c mpvhook_IsDecodable
int mpvhook_IsDecodable(char *buf, int size) {
    if (mpvhook_fn_IsDecodable != 0) {
        return mpvhook_fn_IsDecodable(buf, size);
    }
    return 0;
}

void mpvhook_Init(int nobj, char *work, unsigned int size);

void mpvhook_Finish(void);


// src: DW4 src/cri/mpvhook.c mpvhook_Create
M2vObj *mpvhook_Create(void) __asm__("R_time");
M2vObj *mpvhook_Create(void) {
    if (mpvhook_fn_Create != 0) {
        return mpvhook_fn_Create();
    }
    return 0;
}

void mpvhook_Destroy(M2vObj *lower);

void mpvhook_MbCbFn(void);

void mpvhook_SetCond(M2vObj *lower, int no, M2vCondFn fn);

void mpvhook_SetErrFunc(M2vObj *lower, int (*func)(void *obj), void *obj);

void mpvhook_GetErrInf(M2vObj *lower, M2vErrInf *inf);

void mpvhook_DecodeFrm(void);

void mpvhook_SkipFrm(M2vObj *lower, SfdSj *sj);

void mpvhook_SetUsrSj(M2vObj *lower, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj);

void mpvhook_SetPicUsrBuf(M2vObj *lower, char *buf, int size);

void mpvhook_GetPicUsr(M2vObj *lower, char **buf, int *len);

int mpvhook_DecodePicAtr(M2vObj *lower, SfdSj *sj);

void mpvhook_GetPicAtr(M2vObj *lower, M2vPicAtr *picatr);

void mpvhook_GetBitRate(M2vObj *lower, int *bit_rate);

void mpvhook_GetVbvBufSiz(M2vObj *lower, int *vbv_size, int *vbv_delay, int *reserved);

void mpvhook_GetLinkFlg(M2vObj *lower, int *closed_gop, int *broken_link);
