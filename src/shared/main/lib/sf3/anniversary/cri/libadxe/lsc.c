// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/lsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/structs.h"

#include "sf3/private/libadxe/lsc.h"
#include "sf3/private/libadxe/lsc_crs.h"
#include "sf3/private/libadxe/lsc_err.h"
#include "sf3/private/libadxe/lsc_ini.h"
#include "sf3/private/libadxe/lsc_svr.h"

#include "sf3/cri_xpt.h"
#include "sf3/sj.h"

#include "sf3/string.h"


// src: SF3 src/anniversary/cri/libadxe/lsc.c lsc_Alloc
LSC lsc_Alloc() {
    LSC lsc = NULL;
    Sint32 i;

    for (i = 0; i < LSC_MAX_OBJ; i++) {
        if (lsc_obj[i].used == 0) {
            lsc = &lsc_obj[i];
            break;
        }
    }

    return lsc;
}

LSC LSC_Create(SJ sj);

void LSC_Destroy(LSC lsc);

void LSC_SetStmHndl(LSC lsc, ADXSTM stm);

#if defined(TARGET_PS2)
#else
Sint32 LSC_EntryFname(LSC lsc);
#endif

Sint32 LSC_EntryFileRange(LSC lsc, const Char8* fname, void* dir, Sint32 ofst, Sint32 fnsct);

void LSC_ResetEntry(LSC lsc);

void LSC_Start(LSC lsc);

void LSC_Stop(LSC lsc);


extern char D_0021EFE8[];
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_Pause
void LSC_Pause(LSC lsc, Sint32 sw) {
    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }

    if (sw == 1) {
        lsc->unk4 = 1;
    } else {
        lsc->unk4 = 0;
    }
}


// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_ExecServer
void LSC_ExecServer() {
    LSC lsc;
    Sint32 i;

    for (i = 0; i < LSC_MAX_OBJ; i++) {
        lsc = &lsc_obj[i];

        if (lsc->used == 1) {
            lsc_ExecHndl(lsc);
        }
    }
}


extern char D_0021EFE8[];
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetStat
Sint8 LSC_GetStat(LSC lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }

    return lsc->stat;
}


extern char D_0021EFE8[];
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetNumStm
Sint32 LSC_GetNumStm(LSC lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }

    return lsc->num_stm;
}


extern char D_0021EFE8[];
extern char D_0021F038[];
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetStmId
Sint32 LSC_GetStmId(LSC lsc, Sint32 no) {
    Sint32 stream_index;

    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }

    if (no < 0 || no >= lsc->num_stm) {
        LSC_CallErrFunc(D_0021F038 /* "E0009: Illigal parameter no=%d\n" */, no);
        return -1;
    }

    stream_index = (lsc->unk20 + no) % LSC_MAX_STM;
    return lsc->stm[stream_index].id;
}


extern char D_0021EFE8[];
extern char D_0021F058[];
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetStmFname
const Char8* LSC_GetStmFname(LSC lsc, Sint32 stm_id) {
    Sint32 i;

    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return NULL;
    }

    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stm[i].id == stm_id) {
            break;
        }
    }

    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, stm_id);
        return NULL;
    }

    return lsc->stm[i].fname;
}

Sint32 LSC_GetStmStat(LSC lsc, Sint32 stm_id);

Sint32 LSC_GetStmRdSct(LSC lsc, Sint32 stm_id);

void LSC_SetFlowLimit(LSC lsc, Sint32 min);

Sint32 LSC_GetFlowLimit(LSC lsc);



void LSC_SetLpFlg(LSC lsc, Sint32 flg);
