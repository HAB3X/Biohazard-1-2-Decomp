// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsIsExistFile.c */
/* CRI file system (CVFS): asking for a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsIsExistFile_1_illegal_file_name[];
extern char cvFsIsExistFile_3_device_not_found[];
extern char cvFsIsExistFile_4_vtbl_error[];

/* Asks whether a file exists, from the device named in its path. In: `path`. Out: the device's answer (1 when it
   exists), or 0 on an error (reported). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsIsExistFile
int cvFsIsExistFile(const char *path) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;

    /* Step 1. Split the path into device and file name. */
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsIsExistFile_1_illegal_file_name);
        return 0;
    }
    /* Step 2. Find the device's table of file functions. */
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* A mistake in CRI's code: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsIsExistFile_3_device_not_found);
    }
    /* Step 3. Ask the device. */
    if (vtbl->is_exist_file != 0) {
        return vtbl->is_exist_file(fname);
    }
    cvFsError(cvFsIsExistFile_4_vtbl_error);
    return 0;
}
