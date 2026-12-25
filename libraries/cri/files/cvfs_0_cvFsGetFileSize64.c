// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetFileSize64.c */
/* CRI file system (CVFS): file size in 64 bits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

/* Asks how big a file is, for files over 2 gigabytes. A size that big does not fit in one of the console's usual
   numbers, so the device gives it in two parts: the upper part counts in steps of 4 gigabytes, the lower part the rest.
   Out: the size in bytes, 0 when the device cannot say. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetFileSize64
long long cvFsGetFileSize64(const char *path) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    long long size = 0;
    int high;

    getDevName(devname, fname, path);
    vtbl = variousProc(devname, fname, path);
    /* A mistake in CRI's code, as in its sister functions: a missing device (vtbl 0) is not checked before its
       table is read. */
    if (vtbl->opt_fn1 != 0) {
        high = vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE64_HIGH, fname, 0);
        size = ((long long)high << 32)
             + (unsigned int)vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE64_LOW, fname, 0);
    }
    return size;
}
