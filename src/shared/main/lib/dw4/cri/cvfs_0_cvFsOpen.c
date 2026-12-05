// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsOpen_1_illegal_file_name[];

extern char cvFsOpen_3_failed_handle_alloced[];

extern char cvFsOpen_4_device_not_found[];

extern char cvFsOpen_5_vtbl_error[];

extern char cvFsOpen_6_open_failed[];

void cvFsError(const char *msg);

CvFsVtbl *variousProc(char *devname, char *fname, const char *path);

// src: DW4 src/cri/cvfs.c cvFsOpen
CvFsHandle *cvFsOpen(const char *path, void *atr, int rw)  {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsHandle *hdl;
    CvFsVtbl *vtbl;

    if (path == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    hdl = allocCvFsHn();
    if (hdl == 0) {
        cvFsError(cvFsOpen_3_failed_handle_alloced);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    hdl->vtbl = vtbl;
    if (vtbl == 0) {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_4_device_not_found);
        return 0;
    }
    if (vtbl->open != 0) {
        hdl->fd = vtbl->open(fname, atr, rw);
    } else {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_5_vtbl_error);
        return 0;
    }
    if (hdl->fd == 0) {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_6_open_failed);
        return 0;
    }
    return hdl;
}

CvFsHandle *allocCvFsHn(void);

void releaseCvFsHn(CvFsHandle *hdl);

void getDevName(char *devname, char *fname, const char *path);
