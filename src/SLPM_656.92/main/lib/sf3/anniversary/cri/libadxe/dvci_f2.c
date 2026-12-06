// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define dvCiExecHndl dvci_update_handle_from_request_state
#define dvg_ci_obj D_00203260
#include "sf3/common.h"
#include "sf3/private/libadxe/cri_srd.h"
#include "sf3/private/libadxe/dvci_sub.h"
#include "sf3/private/libadxe/structs.h"
#include "sf3/private/libadxe/svm.h"
#include "sf3/cri_xpt.h"
#include "sf3/eekernel.h"
#include "sf3/libcdvd.h"
#include "sf3/string.h"

void dvCiExecServer();

Sint32 dvCiGetStat(DVG_CI handl);

void dvCiExecHndl(DVG_CI dvg_ci);

extern void (*dvg_ci_err_func)(void*, const Char8*, void*);

extern void* dvg_ci_err_obj;

extern Sint32 dvci_execserver_enter_flg;

extern DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ];

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg)  {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}

void dvCiExecHndl(DVG_CI dvg_ci);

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

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiGetStat
Sint32 dvCiGetStat(DVG_CI handl)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_00225468 /* "E0092912:handl is null." */);
        return 0;
    }

    return handl->stat;
}
