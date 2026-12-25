// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsst_2_f2.c */
/* CRI Sofdec player: an input stream of its own (SST), the table's function at offset 44.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/mwply.h"

typedef struct MwsfdInputCbTbl {
    void (*init)(void);                                        /* 0 */
    void (*finish)(void);                                      /* 4 */
    int (*calcWork)(int *size0, int *size1, int *size2);       /* 8 */
    int (*create)(char *work, int size);                       /* 12 */
    void (*destroy)(int hn);                                   /* 16 */
    void (*start)(int hn, SfdSj *sj);                          /* 20 */
    void (*stop)(int hn);                                      /* 24 */
    int (*getStat)(int hn);                                    /* 28 */
    void (*func32)(int hn, int a, int b);                      /* 32: MWSST_GetTime calls it */
    void (*pause)(int hn, int sw);                             /* 36 */
    void (*func40)(int hn, int arg);                           /* 40: MWSST_SetOutVol calls it */
    int (*func44)(int hn);                                     /* 44: MWSST_GetOutVol calls it */
} MwsfdInputCbTbl;

MwsfdInputCbTbl *mwsst_GetCbTbl(void);
int MWSST_IsEnable(MwsfdSst *sst);

/* Gives the add-on sound-track player's volume; 0 when there is none. No code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_GetOutVol
int MWSST_GetOutVol(MwsfdSst *sst) {
    MwsfdInputCbTbl *tbl;
    int hn;
    int result = 0;

    if (MWSST_IsEnable(sst) != 1) {
        return 0;
    }
    tbl = mwsst_GetCbTbl();
    hn = sst->extHn;
    if (tbl != 0 && tbl->func44 != 0) {
        result = tbl->func44(hn);
    }
    return result;
}
