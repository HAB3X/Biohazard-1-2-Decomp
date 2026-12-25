// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* FILE 2 ONLY | libraries > cri > files > dvci_f2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define dvCiExecHndl dvci_update_handle_from_request_state
#include "cri/common_11.h"
#include "cri/cri_srd_2.h"
#include "cri/dvci_sub.h"
#include "cri/structs_2.h"
#include "cri/svm_2.h"
#include "cri/libcdvd_2.h"

void dvCiExecHndl(DVG_CI dvg_ci);

extern void (*dvg_ci_err_func)(void*, const Char8*, void*);

extern void* dvg_ci_err_obj;

extern Sint32 dvci_execserver_enter_flg;

extern DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ];

/* Hands an error message from the game disc device to the registered error function, if there is one. The disc device's
   functions call it on each error.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg)  {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}

/* Does one pass of work for every open file on the game disc. If it is called again while a pass is running, the
   second call does nothing. dvCiStopTr runs it while it waits for a read to stop.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiExecServer
void dvCiExecServer()  {
    DVG_CI dvg_ci;
    Sint32 i;

    if (SVM_TestAndSet(&dvci_execserver_enter_flg) == 0) {
        return;
    }

    for (i = 0; i < DVG_CI_MAX_OBJ; i++) {
        dvg_ci = &dvg_ci_obj[i];

        if (dvg_ci->used == 1) {
            dvCiExecHndl(dvg_ci);
        }
    }

    dvci_execserver_enter_flg = 0;
}

extern char D_00225468[];

/* Gives the state of an open file on the game disc: 0 idle, 1 read finished, 2 reading, 3 failed. A missing record is
   reported as an error and gives 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiGetStat
Sint32 dvCiGetStat(DVG_CI handl)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_00225468 /* "E0092912:handl is null." */);
        return 0;
    }

    return handl->stat;
}
