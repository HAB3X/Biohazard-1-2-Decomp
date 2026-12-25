// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsAddDev.c */
/* CRI file system (CVFS): adding a device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

const char cvFsAddDev_1_illegal_device_name[] = "cvFsAddDev #1:illegal device name";
const char cvFsAddDev_2_illegal_I_F_func_name[] = "cvFsAddDev #2:illegal I/F func name";
const char cvFsAddDev_3_failed_added_a_device[] = "cvFsAddDev #3:failed added a device";

/* Adds a device (a place files can come from: the game disc, or the developer's computer) to CRI's file layer (cvFs,
   the part that sends each file request to the right device). In: `devname`, its name; `get_if`, the function that
   gives the device's table of file functions; `prm`, a value passed on to the device. A missing name or function, or a
   full device list, is reported as an error. The device's errors are routed to the game's error function. The sound
   library's disc and developer's-computer set-ups (ADXPS2_SetupDvdFs, ADXPS2_SetupHostFs) call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsAddDev
void cvFsAddDev(char *devname, CvFsVtbl *(*get_if)(void), void *prm) {
    extern char *volatile cvfs_build;
    CvFsVtbl *vtbl;

    /* The read keeps the build text in the program. */
    (void)cvfs_build;
    if (devname == 0) {
        cvFsError(cvFsAddDev_1_illegal_device_name);
        return;
    }
    if (get_if == 0) {
        cvFsError(cvFsAddDev_2_illegal_I_F_func_name);
        return;
    }
    vtbl = addDevice(devname, get_if);
    if (vtbl == 0) {
        cvFsError(cvFsAddDev_3_failed_added_a_device);
        return;
    }
    if (vtbl->entry_err_func != 0) {
        vtbl->entry_err_func(cvFsCallUsrErrFn, 0);
    }
}

