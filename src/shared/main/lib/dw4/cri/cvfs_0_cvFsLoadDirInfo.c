// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsIsExistFile_2_illegal_device_name[];

void cvFsError(const char *msg);

CvFsVtbl *getDevice(const char *devname);

void getDevName(char *devname, char *fname, const char *path);

void getDefDev(char *devname);

// src: DW4 src/cri/cvfs.c cvFsLoadDirInfo
int cvFsLoadDirInfo(const char *path, void *work, int nfile)  {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int nload;

    getDevName(devname, fname, path);
    nload = 0;
    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            cvFsError(cvFsIsExistFile_2_illegal_device_name);
            return 0;
        }
    }
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl != 0 && vtbl->load_dir_info != 0) {
        nload = vtbl->load_dir_info(path, work, nfile);
    }
    return nload;
}

void addDevName(char *devname, char *fname);
