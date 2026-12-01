// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00325360.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "godhand/MpvHandle.h"
#include "godhand/eeKernel.h"

extern int sfset_IsCondValid();
extern int isEffectiveVer();
extern void sfxalp_ReleaseHn(int a0);
extern int D_003EE338;
extern void Forward33B658_3389F8(void);
extern void Forward33B670_338A10(void);
extern void Forward33BC48_33BD18(void);
extern void Forward33BC48_33BD30(void);
extern void Forward33BC48_33BD48(void);
extern void Forward33BC48_33BD60(void);
extern void Forward33BC48_33BD78(void);
extern void Forward33BC48_33BD90(void);
extern void Forward33BC48_33BDA8(void);
extern void Forward33BC48_33BDC0(void);
extern void SfdTrack_getObj(int, int, int *);
extern void SFBUF_GetFlowCnt(int, int *, int *);
extern long long SFBUF_UpdateFlowCnt(long long, int);
extern void MWSFD_Free(int *a0, int a1);
extern void func_00352AA0(int *a0, int *a1);
extern void SFTIM_Tc2Time(int *a0, int *a1, int *a2);
extern int D_003EE278;
extern int SuspendThread(int threadId);
extern int Obj34D8_SetGlobalEE0B8_IfField48();
extern void (*D_003E9D28)(int);
extern void func_0036C688(void *a0);
extern void func_0036C440(void *a0, int a1);
extern void SFTIM_GetTime(void *a, void *b, void *c);
extern void *getElemInfPtr(int a0, int a1);
extern int isEnableVidFtr(int a0, void *a1);
extern int D_003D84B4;
extern int D_004541C0;
extern void ADXT_Stop(void);
extern void Forward33B658_325C60(void);
extern void PL2ENC_Destroy(void *);
extern void PL2ENC_Finish(void *);
extern void Forward33B670_325C78(void);
extern int Thunk_func_0033B658(int *);
extern int Thunk_func_0033B670(int *);
extern void sfsee_UpdateEByteRate(int a0);
extern void ADXT_Destroy(void *);
extern int D_00459920[];
extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(int *a0);
extern void M2VERR_SetCode(int a0, unsigned int a1);

__attribute__((section(".text.sfsee_GetInSjReadTot")))
int sfsee_GetInSjReadTot(char *a0);

__attribute__((section(".text.sfset_SetUsrCond")))
void sfset_SetUsrCond(void *a0, int a1, int a2);

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DCB0;

typedef struct {
    int field0;
    int field4;
    short field8;
    short fieldA;
    int fieldC;
} CVerData_t_0035DCB0;


// src: GODHAND src/cod/00325360.c SFH_AnlyPketSizLen
int SFH_AnlyPketSizLen(CGObj_t_0035DCB0 *a0, int *a1) {
    CVerData_t_0035DCB0 *s0;
    int v0;

    /* Outbreak's leaves *a1 alone until it is set */
    s0 = (CVerData_t_0035DCB0 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field8;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DD00;

typedef struct {
    int field0;
    int field4;
    int field8;
    int fieldC;
} CVerData_t_0035DD00;


// src: GODHAND src/cod/00325360.c SFH_AnlyPackSiz
int SFH_AnlyPackSiz(CGObj_t_0035DD00 *a0, int *a1) {
    CVerData_t_0035DD00 *s0;
    int v0;

    /* Outbreak's leaves *a1 alone until it is set */
    s0 = (CVerData_t_0035DD00 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->fieldC;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035E080;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int field4;
    int field8;
    int fieldC;
    int field10;
} CVerData_t_0035E080;


// src: GODHAND src/cod/00325360.c SFH_AnlyMaxFrmNum
int SFH_AnlyMaxFrmNum(CGObj_t_0035E080 *a0, int *a1) {
    CVerData_t_0035E080 *s0;
    int v0;

    /* Outbreak's leaves *a1 alone until it is set */
    s0 = (CVerData_t_0035E080 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field10;
    return 1;
}

__attribute__((section(".text.SFX_Destroy")))
void SFX_Destroy(int a0);

__attribute__((section(".text.func_0033A190")))
int func_0033A190(int a0, int a1, int a2);

__attribute__((section(".text.ADXM_ExecSvrAll")))
int ADXM_ExecSvrAll(void);

__attribute__((section(".text.mwPlyCalcWorkCompo")))
int mwPlyCalcWorkCompo(int *a0);

__attribute__((section(".text.sfmpv_UpdateFlowCnt")))
void sfmpv_UpdateFlowCnt(int *a0);

__attribute__((section(".text.mwsfcre_AllFree")))
void mwsfcre_AllFree(int *a0);

__attribute__((section(".text.sfmpv_CalcVideoTotTime")))
int sfmpv_CalcVideoTotTime(int *a0);

__attribute__((section(".text.sftim_GetTimeVsync")))
int sftim_GetTimeVsync(int *a0, int *a1, int *a2);

__attribute__((section(".text.MPV_GetBitRate")))
int MPV_GetBitRate(MpvHandle *hn, unsigned int *rate);

__attribute__((section(".text.sftst_ModifyHist")))
void sftst_ModifyHist(int *a0, int a1);

__attribute__((section(".text.adxm_SuspendThread")))
int adxm_SuspendThread(int a0);

__attribute__((section(".text.SFD_SetSeekPos")))
void SFD_SetSeekPos(int a0, int a1);

__attribute__((section(".text.ADXB_SetAhxDecSmpl")))
void ADXB_SetAhxDecSmpl(int a0, int a1);


// src: GODHAND src/cod/00325360.c SFH_AnlyByteRate
int SFH_AnlyByteRate(void *a0, int *a1) {
    char *s0 = (char *)a0;
    int *s2 = a1;
    char *s1;
    int v0;
    int v1;
    /* Outbreak's leaves the output alone until it is set */
    s1 = *(char **)(s0 + 4) + 0xB0;
    v0 = isEffectiveVer();
    if (v0 == 0) return v0;
    v0 = *(int *)(s0 + 0xC);
    v1 = v0 < 0x6E;
    if (v1) return 0;
    *s2 = *(int *)(s1 + 4);
    return 1;
}

__attribute__((section(".text.MPV_Destroy")))
int MPV_Destroy(MpvHandle *hn);

__attribute__((section(".text.sfply_IsEtime")))
int sfply_IsEtime(void *a0);


// src: GODHAND src/cod/00325360.c SFH_AnlyFtrExpand
int SFH_AnlyFtrExpand(int a0, int a1, int *a2) {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x24);
    return 1;
}

__attribute__((section(".text.dtx_def_sndcbf")))
void dtx_def_sndcbf(int a0, char *a1, int a2);

__attribute__((section(".text.PL2LINK_DetachDolbyProLogicII")))
void PL2LINK_DetachDolbyProLogicII(void *a0);

__attribute__((section(".text.SFBUF_RingGetDlm")))
void SFBUF_RingGetDlm(char *a0, int a1, int *a2, int *a3);

__attribute__((section(".text.SFD_SetFileSize")))
int SFD_SetFileSize(int a0, int a1);

__attribute__((section(".text.SFD_SetByteRate")))
int SFD_SetByteRate(int a0, int a1);


// src: GODHAND src/cod/00325360.c SFH_AnlyFtrColType
int SFH_AnlyFtrColType(int a0, int a1, int *a2) {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x21);
    return 1;
}


// src: GODHAND src/cod/00325360.c SFH_AnlyFtrPicType
int SFH_AnlyFtrPicType(int a0, int a1, int *a2) {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x22);
    return 1;
}


// src: GODHAND src/cod/00325360.c SFH_AnlyFtrFixFlg
int SFH_AnlyFtrFixFlg(int a0, int a1, int *a2) {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x23) & 1;
    return 1;
}

__attribute__((section(".text.func_0032EE88")))
void func_0032EE88(char *a0);

__attribute__((section(".text.SFD_GetFps")))
int SFD_GetFps(int a0, int *a1);

__attribute__((section(".text.MPV_GetLinkFlg")))
int MPV_GetLinkFlg(MpvHandle *hn, int *a1, int *a2);

__attribute__((section(".text.m2v_GetLinkFlg")))
void m2v_GetLinkFlg(int *a0, int *a1, int *a2);
