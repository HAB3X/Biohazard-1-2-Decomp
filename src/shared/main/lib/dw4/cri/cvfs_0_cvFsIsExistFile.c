// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsIsExistFile_1_illegal_file_name[];

extern char cvFsIsExistFile_3_device_not_found[];

extern char cvFsIsExistFile_4_vtbl_error[];

void cvFsError(const char *msg);

CvFsVtbl *variousProc(char *devname, char *fname, const char *path);

void getDevName(char *devname, char *fname, const char *path);

// src: DW4 src/cri/cvfs.c cvFsIsExistFile
int cvFsIsExistFile(const char *path)  {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;

    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsIsExistFile_1_illegal_file_name);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsIsExistFile_3_device_not_found);
    }
    if (vtbl->is_exist_file != 0) {
        return vtbl->is_exist_file(fname);
    }
    cvFsError(cvFsIsExistFile_4_vtbl_error);
    return 0;
}
