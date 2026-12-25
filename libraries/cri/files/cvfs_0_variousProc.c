// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_variousProc.c */
/* CRI file system (CVFS): choosing the device for a path.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Finds the device for a path that has been split, and gets the file name into the form that device wants. With no
   device name, or an unknown one, the usual device is used. In: `devname`, `fname`, the split parts (may be rewritten);
   `path`, the whole path. Out: the device's table of file functions, or 0 when there is no device. Every file-layer
   function that takes a path calls it after getDevName. Its name says only that it does several jobs.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c variousProc
CvFsVtbl *variousProc(char *devname, char *fname, const char *path) {
    CvFsVtbl *vtbl;

    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            return 0;
        }
    }
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        getDefDev(devname);
        vtbl = getDevice(devname);
        if (vtbl == 0) {
            return 0;
        }
        strcpy(fname, path);
    }
    return vtbl;
}

