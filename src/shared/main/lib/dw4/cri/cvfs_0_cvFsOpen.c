// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsAddDev_1_illegal_device_name[];
extern char cvFsAddDev_2_illegal_I_F_func_name[];
extern char cvFsAddDev_3_failed_added_a_device[];
extern char cvFsDelDev_1_illegal_device_name[];
extern char cvFsSetDefDev_1_illegal_device_name[];
extern char cvFsSetDefDev_2_unknown_device_name[];
extern char cvFsOpen_1_illegal_file_name[];
extern char cvFsOpen_3_failed_handle_alloced[];
extern char cvFsOpen_4_device_not_found[];
extern char cvFsOpen_5_vtbl_error[];
extern char cvFsOpen_6_open_failed[];
extern char cvFsClose_1_handle_error[];
extern char cvFsClose_2_vtbl_error[];
extern char cvFsTell_1_handle_error[];
extern char cvFsTell_2_vtbl_error[];
extern char cvFsSeek_1_handle_error[];
extern char cvFsSeek_2_vtbl_error[];
extern char cvFsReqRd_1_handle_error[];
extern char cvFsReqRd_2_vtbl_error[];
extern char cvFsReqWr_1_handle_error[];
extern char cvFsReqWr_2_vtbl_error[];
extern char cvFsStopTr_1_handle_error[];
extern char cvFsStopTr_2_vtbl_error[];
extern char cvFsGetStat_1_handle_error[];
extern char cvFsGetStat_2_vtbl_error[];
extern char cvFsGetFileSize_1_illegal_file_name[];
extern char cvFsGetFileSize_3_device_not_found[];
extern char cvFsGetFileSize_4_vtbl_error[];
extern char cvFsGetFileSizeEx_1_illegal_file_name[];
extern char cvFsGetFileSizeEx_3_device_not_found[];
extern char cvFsGetFileSizeEx_4_vtbl_error[];
extern char cvFsGetFileSizeByHndl_1_illegal_file_handle[];
extern char cvFsGetFreeSize_5_device_not_found[];
extern char cvFsGetFreeSize_6_vtbl_error[];
extern char cvFsGetSctLen_1_handle_error[];
extern char cvFsGetSctLen_2_vtbl_error[];
extern char cvFsSetSctLen_3_handle_error[];
extern char cvFsSetSctLen_4_vtbl_error[];
extern char cvFsGetNumTr_1_handle_error[];
extern char cvFsGetNumTr_2_vtbl_error[];
extern char cvFsChangeDir_1_illegal_directory_name[];
extern char cvFsChangeDir_3_device_not_found[];
extern char cvFsChangeDir_4_vtbl_error[];
extern char cvFsIsExistFile_1_illegal_file_name[];
extern char cvFsIsExistFile_2_illegal_device_name[];
extern char cvFsIsExistFile_3_device_not_found[];
extern char cvFsIsExistFile_4_vtbl_error[];
extern char cvFsGetMaxByteRate_1_handle_error[];
extern char cvFsGetMaxByteRate_2_vtbl_error[];
extern char cvFsMakeDir_1_illegal_directory_name[];
extern char cvFsMakeDir_3_device_not_found[];
extern char cvFsMakeDir_4_vtbl_error[];
extern char cvFsRemoveDir_1_illegal_directory_name[];
extern char cvFsRemoveDir_3_device_not_found[];
extern char cvFsRemoveDir_4_vtbl_error[];
extern char cvFsDeleteFile_1_illegal_file_name[];
extern char cvFsDeleteFile_3_device_not_found[];
extern char cvFsDeleteFile_4_vtbl_error[];
extern char cvFsGetDevName_1_vtbl_error[];
extern char cvFsOptFn1_1_handle_error[];
extern char cvFsOptFn1_2_vtbl_error[];
extern char cvFsOptFn2_1_handle_error[];
extern char cvFsOptFn2_2_vtbl_error[];
extern char cvFsSetCurVolume_1_illegal_device_name[];
extern char cvFsSetCurVolume_2_illegal_image_handle[];
extern char cvFsSetCurVolume_3_device_not_found[];
extern char cvFsAddVolumeEx_1_illegal_device_name[];
extern char cvFsAddVolumeEx_2_illegal_volume_name[];
extern char cvFsAddVolumeEx_3_illegal_image_handle[];
extern char cvFsAddVolumeEx_3_device_not_found[];
extern char cvFsDelVolume_1_illegal_device_name[];
extern char cvFsDelVolume_2_illegal_volume_name[];
extern char cvFsDelVolume_3_device_not_found[];
extern char cvFsGetVolumeInfo_1_illegal_device_name[];
extern char cvFsGetVolumeInfo_2_illegal_volume_name[];
extern char cvFsGetVolumeInfo_3_device_not_found[];
extern char cvFsSetDefVol_1_illegal_device_name[];
extern char cvFsSetDefVol_2_illegal_volume_name[];
extern char cvFsSetDefVol_3_device_not_found[];
extern char percent_s_colon_percent_s[];
extern char cvFsGetNumTr64_1_handle_error[];
extern char cvFsGetFsys64Info_1_handle_error[];

void cvFsCallUsrErrFn(void *obj, const char *msg, int code);

void cvFsError(const char *msg);

void cvFsInit(void);

void cvFsFinish(void);

void cvFsAddDev(char *devname, CvFsVtbl *(*get_if)(void), void *prm);

CvFsVtbl *addDevice(char *devname, CvFsVtbl *(*get_if)(void));

CvFsVtbl *getDevice(const char *devname);

void toUpperStr(char *str);

void cvFsDelDev(const char *devname);

void cvFsSetDefDev(char *devname);

int isExistDev(const char *devname, int len);

char *cvFsGetDefDev(void);

CvFsVtbl *variousProc(char *devname, char *fname, const char *path);


// src: DW4 src/cri/cvfs.c cvFsOpen
CvFsHandle *cvFsOpen(const char *path, void *atr, int rw) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsHandle *hdl;
    CvFsVtbl *vtbl;

    if (path == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    hdl = allocCvFsHn();
    if (hdl == 0) {
        cvFsError(cvFsOpen_3_failed_handle_alloced);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    hdl->vtbl = vtbl;
    if (vtbl == 0) {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_4_device_not_found);
        return 0;
    }
    if (vtbl->open != 0) {
        hdl->fd = vtbl->open(fname, atr, rw);
    } else {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_5_vtbl_error);
        return 0;
    }
    if (hdl->fd == 0) {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_6_open_failed);
        return 0;
    }
    return hdl;
}

CvFsHandle *allocCvFsHn(void);

void releaseCvFsHn(CvFsHandle *hdl);

void getDevName(char *devname, char *fname, const char *path);

void getDefDev(char *devname);

void cvFsClose(CvFsHandle *hdl);

int cvFsTell(CvFsHandle *hdl);

int cvFsSeek(CvFsHandle *hdl, int offset, int origin);

int cvFsReqRd(CvFsHandle *hdl, int nsct, void *buf);

int cvFsReqWr(CvFsHandle *hdl, int nsct, void *buf);

void cvFsStopTr(CvFsHandle *hdl);

void cvFsExecServer(void);

int cvFsGetStat(CvFsHandle *hdl);

int cvFsGetFileSize(const char *path);

int cvFsGetFileSizeEx(const char *path, int arg);

int cvFsGetFileSizeByHndl(CvFsHandle *hdl);

int cvFsGetFreeSize(const char *devname);

int cvFsGetSctLen(CvFsHandle *hdl);

void cvFsSetSctLen(CvFsHandle *hdl, int len);

int cvFsGetNumTr(CvFsHandle *hdl);

int cvFsChangeDir(const char *path);

int cvFsIsExistFile(const char *path);

int cvFsGetNumFiles(const char *devname);

int cvFsLoadDirInfo(const char *path, void *work, int nfile);

int cvFsGetMaxByteRate(CvFsHandle *hdl);

int cvFsMakeDir(const char *path);

int cvFsRemoveDir(const char *path);

int cvFsDeleteFile(const char *path);

char *cvFsGetDevName(CvFsHandle *hdl);

void cvFsEntryErrFunc(CvFsErrFn func, void *obj);

int cvFsOptFn1(CvFsHandle *hdl, int code, int arg);

int cvFsOptFn2(CvFsHandle *hdl, int code, int arg);

int cvFsSetCurVolume(const char *devname, void *image);

int cvFsAddVolume(void);

int cvFsAddVolumeEx(const char *devname, const char *volume, void *image, int option);

int cvFsDelVolume(const char *devname, const char *volume);

int cvFsGetVolumeInfo(const char *devname, const char *volume, void *info);

void cvFsSetDefVol(const char *devname, const char *volume);

int isNeedDevName(const char *devname);

void addDevName(char *devname, char *fname);

int cvFsIsExistDevice(const char *devname);

long long cvFsGetNumTr64(CvFsHandle *hdl);

long long cvFsGetFileSize64(const char *path);

long long cvFsGetFileSizeEx64(const char *path, int arg);

int cvFsGetFsys64Info(CvFsHandle *hdl);
