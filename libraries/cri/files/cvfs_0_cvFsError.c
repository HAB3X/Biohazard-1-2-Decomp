// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsError.c */
/* CRI file system (CVFS): reporting errors, and the calls by file or directory name: sizes, free space,
   directories, deleting.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Reports a file-layer error message to the game's error function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsError
void cvFsError(const char *msg) {
    cvFsCallUsrErrFn(&cvfs_errobj, msg, 0);
}

extern char cvFsGetFileSize_1_illegal_file_name[];
extern char cvFsGetFileSize_3_device_not_found[];
extern char cvFsGetFileSize_4_vtbl_error[];

/* Asks how big a file is. The path may start with a device name; the device answers. In: `path`. Out: the size in
   bytes, or 0 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetFileSize
int cvFsGetFileSize(const char *path) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int size;

    /* Step 1. Split the path into device and file name; both checks report an error. */
    if (path == 0) {
        cvFsError(cvFsGetFileSize_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsGetFileSize_1_illegal_file_name);
        return 0;
    }
    /* Step 2. Find the device's table of file functions. */
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* @bug: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsGetFileSize_3_device_not_found);
    }
    /* Step 3. Ask the device. */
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

/* Asks how big a file is, with one extra value passed on to the device. In: `path`; `arg`. Out: the size in bytes, or
   0 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetFileSizeEx
int cvFsGetFileSizeEx(const char *path, int arg) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int size;

    /* Step 1. Split the path into device and file name. */
    if (path == 0) {
        cvFsError(cvFsGetFileSizeEx_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsGetFileSizeEx_1_illegal_file_name);
        return 0;
    }
    /* Step 2. Find the device's table of file functions. */
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* @bug: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsGetFileSizeEx_3_device_not_found);
    }
    /* Step 3. Ask the device. */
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

/* Asks how much free space a device has. In: `devname`, the device, or nothing for the usual one. Out: the free bytes,
   or 0 on an error or when the device cannot say.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetFreeSize
int cvFsGetFreeSize(const char *devname) {
    char name[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int len;
    int i;
    int size;

    size = 0;
    /* Step 1. Settle the device name. */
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
    /* Step 2. Find the device by name and ask it. */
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

/* Changes the current folder on the device named in a path. In: `path`. Out: the device's result, or -1 on an error
   (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsChangeDir
int cvFsChangeDir(const char *path) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    /* Step 1. Split the path into device and folder name. */
    if (path == 0) {
        cvFsError(cvFsChangeDir_1_illegal_directory_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsChangeDir_1_illegal_directory_name);
        return -1;
    }
    /* Step 2. Find the device's table of file functions. */
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* @bug: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsChangeDir_3_device_not_found);
    }
    /* Step 3. Ask the device. */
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

/* Makes a folder on the device named in a path. In: `path`. Out: the device's result, or -1 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsMakeDir
int cvFsMakeDir(const char *path) {
    /* @bug: room for 48 bytes only, where getDevName writes up to CVFS_PATH_SIZE - 7, as in the calls above. */
    char devname[48];
    char fname[48];
    CvFsVtbl *vtbl;
    int result;

    /* Step 1. Split the path into device and folder name. */
    if (path == 0) {
        cvFsError(cvFsMakeDir_1_illegal_directory_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsMakeDir_1_illegal_directory_name);
        return -1;
    }
    /* Step 2. Find the device's table of file functions. */
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* @bug: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsMakeDir_3_device_not_found);
    }
    /* Step 3. Ask the device. */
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

/* Removes a folder on the device named in a path. In: `path`. Out: the device's result, or -1 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsRemoveDir
int cvFsRemoveDir(const char *path) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    /* Step 1. Split the path into device and folder name. */
    if (path == 0) {
        cvFsError(cvFsRemoveDir_1_illegal_directory_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsRemoveDir_1_illegal_directory_name);
        return -1;
    }
    /* Step 2. Find the device's table of file functions. */
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* @bug: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsRemoveDir_3_device_not_found);
    }
    /* Step 3. Ask the device. */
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

/* Deletes a file on the device named in a path. In: `path`. Out: the device's result, or -1 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsDeleteFile
int cvFsDeleteFile(const char *path) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    /* Step 1. Split the path into device and file name. */
    if (path == 0) {
        cvFsError(cvFsDeleteFile_1_illegal_file_name);
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsDeleteFile_1_illegal_file_name);
        return -1;
    }
    /* Step 2. Find the device's table of file functions. */
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* @bug: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsDeleteFile_3_device_not_found);
    }
    /* Step 3. Ask the device. */
    if (vtbl->delete_file != 0) {
        result = vtbl->delete_file(fname);
    } else {
        cvFsError(cvFsDeleteFile_4_vtbl_error);
        return -1;
    }
    return result;
}
