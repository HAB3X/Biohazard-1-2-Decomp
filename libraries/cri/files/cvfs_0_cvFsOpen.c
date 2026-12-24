// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsOpen.c */
/* CRI file system (CVFS): opening a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsOpen_1_illegal_file_name[];
extern char cvFsOpen_3_failed_handle_alloced[];
extern char cvFsOpen_4_device_not_found[];
extern char cvFsOpen_5_vtbl_error[];
extern char cvFsOpen_6_open_failed[];

/* Opens a file for CRI's sound and movie code. The path may start with a device name; without one the usual device is
   used. In: `path`; `atr`, extra details for the device; `rw`, 0 to read. Out: the open-file record, or 0 on an error
   (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsOpen
CvFsHandle *cvFsOpen(const char *path, void *atr, int rw) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsHandle *hdl;
    CvFsVtbl *vtbl;

    /* Step 1. Split the path into device and file name. */
    if (path == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    /* Step 2. Take a free open-file record. */
    hdl = allocCvFsHn();
    if (hdl == 0) {
        cvFsError(cvFsOpen_3_failed_handle_alloced);
        return 0;
    }
    /* Step 3. Find the device. None: give the record back. */
    vtbl = variousProc(devname, fname, path);
    hdl->vtbl = vtbl;
    if (vtbl == 0) {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_4_device_not_found);
        return 0;
    }
    /* Step 4. Have the device open the file. A device that cannot open files, or a failed open, gives the record
       back. */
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

