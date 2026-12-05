// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXMSG_PrintErr scePrintf
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/sifdev.h"
#define SJX_MAX_OBJ 32

extern enum SjxRpc {
    SJX_RPC_CREATE = 0,
    SJX_RPC_DESTROY = 1,
    SJX_RPC_START = 3
};

extern struct SjxObj {
    signed char used;
    unsigned short cnt;
    SfdSj *sj;       
    void *sjrmt;     
    int line;
    int iopsjx;      
};

extern SjxObj sjx_obj[SJX_MAX_OBJ];

extern char D_0021F7D0[];

// src: DW4 src/cri/sjx.c SJX_Create
SjxObj *SJX_Create(SfdSj *sj, void *sjrmt, int line)  {
    int request[4];
    SjxObj *sjx;
    int i;

    for (i = 0; i < SJX_MAX_OBJ; i++) {
        sjx = &sjx_obj[i];
        if (sjx->used == 0) {
            break;
        }
    }
    if (i == SJX_MAX_OBJ) {
        return 0;
    }
    memset(sjx, 0, sizeof(*sjx));
    sjx->sj = sj;
    sjx->line = line;
    sjx->sjrmt = sjrmt;
    request[0] = (int)sj;
    request[1] = (int)sjrmt;
    request[2] = line;
    request[3] = (int)sjx;
    sjx->iopsjx = DTX_CallUrpc(SJX_RPC_CREATE, request, 4, request, 1);
    if (sjx->iopsjx == 0) {
        ADXMSG_PrintErr(D_0021F7D0 /* "E0100401: can't create SJX of IOP\n" */);
        return 0;
    }
    sjx->used = 1;
    return sjx;
}
