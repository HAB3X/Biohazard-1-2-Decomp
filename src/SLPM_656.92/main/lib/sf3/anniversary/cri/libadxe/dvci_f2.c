// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define dvCiExecHndl func_00139390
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

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define CLAMP(val, min, max) (MAX(MIN((val), (max)), (min)))

void dvCiExecServer();
void dvCiEntryErrFunc(void (*func)(void*, const Char8*, void*), void* obj);
Sint32 dvCiGetFileSize(const Char8* fname);
DVG_CI dvCiOpen(Char8* fname, void* arg1, Sint32 rw);
void dvCiClose(DVG_CI handl);
Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence);
Sint32 dvCiTell(DVG_CI handl);
Sint32 dvCiReqRd(DVG_CI handl, Sint32 nsct, void* buf);
void dvCiStopTr(DVG_CI handl);
Sint32 dvCiGetStat(DVG_CI handl);
Sint32 dvCiGetSctLen();
Sint32 dvCiGetNumTr(DVG_CI handl);
Sint32 dvCiIsExistFile(const Char8* fname);
Sint32 dvCiOptFn1(DVG_CI handl, Sint32 arg1);
void dvCiExecHndl(DVG_CI dvg_ci);

extern Char8* volatile dvg_ci_build;
extern void (*dvg_ci_err_func)(void*, const Char8*, void*);
extern void* dvg_ci_err_obj;
extern Sint32 dvg_ci_dvd_layer;
extern Sint32 dvci_execserver_enter_flg;

extern CVFSDevice dvg_ci_vtbl;

extern DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ];
extern Char8 dvg_ci_fname[297];

CVFSDevice* dvCiGetInterface();


// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg) {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}

Sint32 dvCiCdSearchFile(sceCdlFILE* fp, const Char8* fname);


void dvCiExecHndl(DVG_CI dvg_ci);


// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiExecServer
void dvCiExecServer() {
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

void dvCiEntryErrFunc(void (*func)(void*, const Char8*, void*), void* obj);

void dvci_to_large_to_yen(Char8* path);

Sint32 dvCiIsExistFile(const Char8* fname);

Sint32 dvCiGetFileSize(const Char8* fname);

DVG_CI dvci_alloc();

void dvci_free(DVG_CI dvg_ci);

DVG_CI dvCiOpen(Char8* fname, void* arg1, Sint32 rw);

void dvCiClose(DVG_CI handl);

Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence);

Sint32 dvCiTell(DVG_CI handl);

Sint32 dvCiReqRd(DVG_CI handl, Sint32 nsct, void* buf);

void dvCiStopTr(DVG_CI handl);


extern char D_00225468[];
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiGetStat
Sint32 dvCiGetStat(DVG_CI handl) {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_00225468 /* "E0092912:handl is null." */);
        return 0;
    }

    return handl->stat;
}

Sint32 dvCiGetSctLen();

Sint32 dvCiGetNumTr(DVG_CI handl);





Sint32 dvci_getfilesize32(const Char8* fname);

Sint32 dvci_getnumtr_upper(DVG_CI handl);

Sint32 dvci_getnumtr_lower(DVG_CI handl);

Sint32 dvci_filesize_upper(const Char8* fname);

Sint32 dvci_filesize_lower(const Char8* fname);

Sint32 dvCiOptFn1(DVG_CI handl, Sint32 arg1);
