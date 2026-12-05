// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

void cvFsCallUsrErrFn(void *obj, const char *msg, int code);

// src: DW4 src/cri/cvfs.c cvFsError
void cvFsError(const char *msg)  {
    cvFsCallUsrErrFn(&cvfs_errobj, msg, 0);
}

extern char cvFsGetFileSize_1_illegal_file_name[];
extern char cvFsGetFileSize_3_device_not_found[];
extern char cvFsGetFileSize_4_vtbl_error[];
CvFsVtbl *variousProc(char *devname, char *fname, const char *path);
void getDevName(char *devname, char *fname, const char *path);

// src: DW4 src/cri/cvfs.c cvFsGetFileSize
int cvFsGetFileSize(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int size;

    if (path == 0) {
        cvFsError(cvFsGetFileSize_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsGetFileSize_1_illegal_file_name);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsGetFileSize_3_device_not_found);
    }
    if (vtbl->get_file_size != 0) {
        size = vtbl->get_file_size(fname);
    } else {
        cvFsError(cvFsGetFileSize_4_vtbl_error);
        return 0;
    }
    return size;
}

extern char cvFsGetFileSizeEx_1_illegal_file_name[];
extern char cvFsGetFileSizeEx_3_device_not_found[];
extern char cvFsGetFileSizeEx_4_vtbl_error[];

// src: DW4 src/cri/cvfs.c cvFsGetFileSizeEx
int cvFsGetFileSizeEx(const char *path, int arg)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int size;

    if (path == 0) {
        cvFsError(cvFsGetFileSizeEx_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsGetFileSizeEx_1_illegal_file_name);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsGetFileSizeEx_3_device_not_found);
    }
    if (vtbl->get_file_size_ex != 0) {
        size = vtbl->get_file_size_ex(fname, arg);
    } else {
        cvFsError(cvFsGetFileSizeEx_4_vtbl_error);
        return 0;
    }
    return size;
}

extern char cvFsGetFreeSize_5_device_not_found[];
extern char cvFsGetFreeSize_6_vtbl_error[];
void getDefDev(char *devname);

// src: DW4 src/cri/cvfs.c cvFsGetFreeSize
int cvFsGetFreeSize(const char *devname)
{
    char name[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int len;
    int i;
    int size;

    size = 0;
    if (devname == 0 || devname[0] == 0) {
        getDefDev(name);
        if (name[0] == 0) {
            cvFsError(cvFsGetFreeSize_5_device_not_found);
            return 0;
        }
    } else {
        memcpy(name, devname, strlen(devname) + 1);
    }
    len = strlen(name);
    if (len <= 0) {
        cvFsError(cvFsGetFreeSize_5_device_not_found);
        return 0;
    }
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0) {
            vtbl = cvfs_devices[i].vtbl;
            if (vtbl != 0) {
                if (vtbl->get_free_size != 0) {
                    size = vtbl->get_free_size();
                }
            } else {
                cvFsError(cvFsGetFreeSize_6_vtbl_error);
                return 0;
            }
        }
    }
    return size;
}

extern char cvFsChangeDir_1_illegal_directory_name[];
extern char cvFsChangeDir_3_device_not_found[];
extern char cvFsChangeDir_4_vtbl_error[];

// src: DW4 src/cri/cvfs.c cvFsChangeDir
int cvFsChangeDir(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError(cvFsChangeDir_1_illegal_directory_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsChangeDir_1_illegal_directory_name);
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsChangeDir_3_device_not_found);
    }
    if (vtbl->change_dir != 0) {
        result = vtbl->change_dir(fname);
    } else {
        cvFsError(cvFsChangeDir_4_vtbl_error);
        return -1;
    }
    return result;
}

extern char cvFsMakeDir_1_illegal_directory_name[];
extern char cvFsMakeDir_3_device_not_found[];
extern char cvFsMakeDir_4_vtbl_error[];

// src: DW4 src/cri/cvfs.c cvFsMakeDir
int cvFsMakeDir(const char *path)
{
    /* Retail's frame holds 48-byte name buffers here, not the 304 bytes of its siblings. */
    char devname[48];
    char fname[48];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError(cvFsMakeDir_1_illegal_directory_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsMakeDir_1_illegal_directory_name);
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsMakeDir_3_device_not_found);
    }
    if (vtbl->make_dir != 0) {
        result = vtbl->make_dir(fname);
    } else {
        cvFsError(cvFsMakeDir_4_vtbl_error);
        return -1;
    }
    return result;
}

extern char cvFsRemoveDir_1_illegal_directory_name[];
extern char cvFsRemoveDir_3_device_not_found[];
extern char cvFsRemoveDir_4_vtbl_error[];

// src: DW4 src/cri/cvfs.c cvFsRemoveDir
int cvFsRemoveDir(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError(cvFsRemoveDir_1_illegal_directory_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsRemoveDir_1_illegal_directory_name);
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsRemoveDir_3_device_not_found);
    }
    if (vtbl->remove_dir != 0) {
        result = vtbl->remove_dir(fname);
    } else {
        cvFsError(cvFsRemoveDir_4_vtbl_error);
        return -1;
    }
    return result;
}

extern char cvFsDeleteFile_1_illegal_file_name[];
extern char cvFsDeleteFile_3_device_not_found[];
extern char cvFsDeleteFile_4_vtbl_error[];

// src: DW4 src/cri/cvfs.c cvFsDeleteFile
int cvFsDeleteFile(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError(cvFsDeleteFile_1_illegal_file_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsDeleteFile_1_illegal_file_name);
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsDeleteFile_3_device_not_found);
    }
    if (vtbl->delete_file != 0) {
        result = vtbl->delete_file(fname);
    } else {
        cvFsError(cvFsDeleteFile_4_vtbl_error);
        return -1;
    }
    return result;
}
