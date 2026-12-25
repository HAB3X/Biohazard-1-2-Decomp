// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsLoadDirInfo.c */
/* CRI file system (CVFS): reading a directory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsIsExistFile_2_illegal_device_name[];

/* Has a device read the list of files in a folder. In: `path`, the folder; `work`, where to put the entries; `nfile`,
   the most to read. Out: how many it read, 0 when there is no device. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsLoadDirInfo
int cvFsLoadDirInfo(const char *path, void *work, int nfile) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int nload;

    getDevName(devname, fname, path);
    nload = 0;
    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            /* A mistake in CRI's code: the error text is cvFsIsExistFile's, not this one's (the step was copied). */
            cvFsError(cvFsIsExistFile_2_illegal_device_name);
            return 0;
        }
    }
    /* The device name is put in front of fname, but fname is not used after this: the device gets `path`. */
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl != 0 && vtbl->load_dir_info != 0) {
        nload = vtbl->load_dir_info(path, work, nfile);
    }
    return nload;
}

