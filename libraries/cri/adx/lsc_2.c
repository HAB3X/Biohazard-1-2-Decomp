// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > lsc_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/lsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/lsc_2.h"
#include "cri/lsc_crs.h"
#include "cri/lsc_err.h"
#include "cri/lsc_ini.h"
#include "cri/lsc_svr.h"
#include "cri/cri_xpt_2.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

/* Finds a free file queue record. Out: the record, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc.c lsc_Alloc
LSC lsc_Alloc()  {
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

#if defined(TARGET_PS2)
#else
#endif

extern char D_0021EFE8[];

/* Pauses a file queue (1) or lets it carry on (0). A missing queue is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_Pause
void LSC_Pause(LSC lsc, Sint32 sw)  {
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

/* Does one round of work for every file queue in use.
   Games: Both games; File 2 also has its own copy in func_0013CD00_f2.c.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_ExecServer
void LSC_ExecServer()  {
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

/* Gives a queue's state: stopped, waiting for a file, working or failed. -1 with an error report when the queue is
   missing.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetStat
Sint8 LSC_GetStat(LSC lsc)  {
    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }

    return lsc->stat;
}

extern char D_0021EFE8[];

/* Gives how many entries are in a queue. -1 with an error report when the queue is missing.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetNumStm
Sint32 LSC_GetNumStm(LSC lsc)  {
    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }

    return lsc->num_stm;
}

extern char D_0021EFE8[];

extern char D_0021F038[];

/* Gives the number of the entry at a given place in a queue, counted from the one being read. -1 with an error
   report when the queue is missing or the place is outside it.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetStmId
Sint32 LSC_GetStmId(LSC lsc, Sint32 no)  {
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

/* Gives the file name of the entry with a given number in a file queue. Out: the name; 0 with an error report when
   the queue is missing or has no such entry.
   Games: Both games; File 2 also has its own copy in func_0013CE50_f2.c.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/lsc.c LSC_GetStmFname
const Char8* LSC_GetStmFname(LSC lsc, Sint32 stm_id)  {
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
