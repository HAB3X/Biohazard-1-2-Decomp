// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00323a00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_003D9F74 htci_execserver_enter_flg
#define D_003D9FE0 htg_ci_obj
#define htCiExecHndl func_0013ADD0
#include "godhand/criStm.h"
#include "godhand/globals.h"

extern void sfadxt_WtPause(void *, void *, int);
extern int MPSLIB_CheckHn(void *);
extern int D_003EAEC8;
extern void func_00323AA0(int a0);
extern int D_003C7420;
extern void adxPly_destroy(int a0);
extern int D_003D1488;
extern void func_0032E720(int a0);
extern int D_003DA5F8;
extern void lsc_ExecHndl(int a0);
extern void SFTIM_GetTimeOneFrmVideo(void *, int *, int *);
extern void sftim_AddHnVbIn(void *, int, int);
extern void sftim_AddExtClock(void *, int, int);
extern int Obj0000_Set_D_003EE2BC_358A28(int a0);
extern int MWSFSVM_Error(char *msg);
extern int MWSTM_IsFsStatErr(void *a0);
extern int Obj35C0_GetIndexed_1F30_C338(void *a, int b);
extern void Obj35C0_SetIndexed_1F30_C320(void *a, int b, int c);
extern int Obj35C0_GetIndexed_1F34_C368(void *a, int b);
extern void Obj35C0_SetIndexed_1F34_C350(void *a, int b, int c);
extern void *getElemInfPtr(void *a, int b);
extern void Forward3B0640_33F3D0(int a0, int a1);
extern int sfmps_CopySj(int a0, int a1, int a2, int a3);
extern int GetArrayElemA0C_35A1C8(int a0, int a1);
extern void func_003B1F28(int a0, int a1);
extern void func_00331D40(int a0, int a1, int a2);
extern void func_00331D78(void);
extern char D_003D9150[];
extern void dvCiExecHndl(char *a0);
extern char D_003D9FE0[];
extern void htCiExecHndl(char *a0);
extern void LogPrintf(char *a0);
extern int D_003E9068;
extern void DTX_Destroy(int a0);
extern void Tramp_sceSifFreeSysMemory_3B5A50(int a0);
extern void DTX_Finish(void);

__attribute__((section(".text.sfadxt_DoPause")))
void sfadxt_DoPause(void *a0, int a1);

__attribute__((section(".text.MPS_SetSystemFn")))
void MPS_SetSystemFn(int *a0, int a1, int a2);

__attribute__((section(".text.MPS_SetPsMapFn")))
void MPS_SetPsMapFn(int *a0, int a1, int a2);

__attribute__((section(".text.PS2RNA_GetNumRoom")))
int PS2RNA_GetNumRoom(int *a0);

__attribute__((section(".text.sfply_TrStop")))
int sfply_TrStop(int *a0);

__attribute__((section(".text.func_00323B80")))
void func_00323B80(void);

__attribute__((section(".text.func_00329AF0")))
void func_00329AF0(void);

__attribute__((section(".text.aixp_DestroyAll")))
void aixp_DestroyAll(void);

__attribute__((section(".text.func_00335A40")))
void func_00335A40(void);

__attribute__((section(".text.MWSFTAG_SetAinfSj")))
int MWSFTAG_SetAinfSj(int a0);

__attribute__((section(".text.MWSFTAG_ClearUsrSj")))
int MWSFTAG_ClearUsrSj(int a0);

__attribute__((section(".text.SFTIM_Pause")))
void SFTIM_Pause(void *a0, int a1);

__attribute__((section(".text.PS2RNA_GetNumData")))
int PS2RNA_GetNumData(int a0);

__attribute__((section(".text.sfply_IsStartSync")))
int sfply_IsStartSync(int a0);

__attribute__((section(".text.sfply_ChkCrePara")))
int sfply_ChkCrePara(int a0);

__attribute__((section(".text.SFPLY_Stop")))
int SFPLY_Stop(char *a0);

__attribute__((section(".text.func_00344C30")))
int func_00344C30(int a0);

__attribute__((section(".text.mwsfd_CheckFsErr")))
void mwsfd_CheckFsErr(void *a0);

__attribute__((section(".text.func_0034B7A8")))
void func_0034B7A8(void *a0);

__attribute__((section(".text.func_0034B818")))
void func_0034B818(void *a0);

__attribute__((section(".text.SFH_AnlyElemChNum")))
int SFH_AnlyElemChNum(void *a0, int a1, int *a2);

__attribute__((section(".text.SFH_AnlyElemSmpHz")))
int SFH_AnlyElemSmpHz(int a0, int a1, int *a2);

__attribute__((section(".text.calcPictureCodingExt")))
void calcPictureCodingExt(int *a0);

__attribute__((section(".text.adxf_CloseSjStm")))
void adxf_CloseSjStm(int *a0);

__attribute__((section(".text.sfmps_CopyElemOutSj")))
int sfmps_CopyElemOutSj(int a0, int (*a1)(int, int), int a2, int a3, int a4, int a5);

__attribute__((section(".text.SFMPV_Seek")))
int SFMPV_Seek(int a0);

__attribute__((section(".text.SFH_AnlyElemCodecAud")))
int SFH_AnlyElemCodecAud(int a0, int a1, int *a2);

__attribute__((section(".text.SFH_AnlyElemCodecVid")))
int SFH_AnlyElemCodecVid(int a0, int a1, int *a2);

__attribute__((section(".text.SFH_AnlyElemPicRate")))
int SFH_AnlyElemPicRate(int a0, int a1, int *a2);

__attribute__((section(".text.func_00331E70")))
int func_00331E70(int a0, int a1, int a2);

__attribute__((section(".text.func_00331FA8")))
int func_00331FA8(int a0, int a1, int a2);

__attribute__((section(".text.SFH_AnlyElemBitRate")))
int SFH_AnlyElemBitRate(int a0, int a1, int *a2);

__attribute__((section(".text.dvCiExecServer")))
void dvCiExecServer(void);


// src: GODHAND src/cod/00323a00.c htCiExecServer
void htCiExecServer(void) {
    int s2;
    char *s0;
    int s1;
    if (SVM_TestAndSet(&D_003D9F74) != 0) {
        s2 = 1;
        s0 = D_003D9FE0;
        s1 = 0xC;
        do {
            if (*s0 == s2) {
                htCiExecHndl(s0);
            }
            s1--;
            s0 += 0x30;
        } while (s1 >= 0);
        D_003D9F74 = 0;
    }
}

__attribute__((section(".text.func_00338710")))
void func_00338710(int a0, int a1);

__attribute__((section(".text.SJX_Finish")))
void SJX_Finish(void);
