// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetFileSizeEx64.c */
/* CRI file system (CVFS): file size in 64 bits, with an argument for the device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

/* Asks how big a file is, for files over 2 gigabytes (the size comes in two parts, as in cvFsGetFileSize64). In:
   `path`, the file; `arg`, a value passed on to the device unchanged, whose use is not known yet. Out: the size in
   bytes, 0 when the device is not found or cannot say. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetFileSizeEx64
long long cvFsGetFileSizeEx64(const char *path, int arg) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    long long size;
    int high;

    /* A mistake in CRI's code: looks the device up before getDevName has set devname. */
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        return 0;
    }
    getDevName(devname, fname, path);
    size = 0;
    if (vtbl->opt_fn1 != 0) {
        high = vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE_EX64_HIGH, fname, arg);
        size = ((long long)high << 32)
             + (unsigned int)vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE_EX64_LOW, fname, arg);
    }
    return size;
}
