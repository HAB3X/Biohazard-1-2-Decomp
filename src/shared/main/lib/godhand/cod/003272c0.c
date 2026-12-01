// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003272c0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "godhand/MpvDec.h"

extern void SFTIM_GetNowTime(int a0, int *out0, int *out1);
extern void sftim_ResetVtimeTmr(int a0, int a1);
extern int Obj35C0_GetIndexed_1F34_C368(int a0, int a1);
extern int Obj35D0_ReturnOne_D048(int a0);
extern int Obj35C0_SetIndexed_1F34_C350(int a0, int a1, int a2);
extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(int a0, int a1);
extern int M2VERR_SetCode(int a0, int a1);
extern void func_0036DE80(int a0);
extern volatile int D_003DA5D8;
extern int D_003DA5F0;
extern int D_003DA5F8;
extern void Forward33B658_335CE8(int *);
extern void Forward33B670_335D00(int *);
extern void func_003A52F0(void *, int, int);
extern void func_00335DD0(void);
extern void func_00335D18(int, int);
extern int Obj35C0_IsIndexedSet_1F3C_C380(int, int);
extern int GetArrayElemA0C_35A1C8(int, int);
extern void *getElemInfPtr(void *, int);
extern void func_00335D40(void *);
extern void ADXSTM_Stop(void *);
extern void func_00335848(void *);
extern int D_00454CD8;
extern int GetD003EE078_3463F8();
extern void mwrsc_WaitSprDmaEnd();
extern int SprMem_save(int scratchpadOffset, int byteCount, void *destination);
extern void MWDMA_WaitEnd(int a0);
extern int SprMem_restore(void *source, int byteCount, int scratchpadOffset);
extern int D_003EE080;
extern int D_0075CC80;
extern int D_00758C80;
extern void func_00345B38(void *a0);
extern void func_00345F48(void *a0, int a1);
extern int SFD_SetConcatPlay(int a0);
extern int MWSFSVM_Error(char *msg);
extern char D_004592D0[];
extern void sfbuf_PeekChunk(void *buf, int a1, void *out0, void *out1);
extern int D_00766CE8[];
extern void MPS_GetPackHd(int a0, int *a1);
extern void MPS_GetSysHd(int a0, int *a1, int a2);
extern void PushGlobalD8478History_331C78(int);
extern void Forward3A52F0_334500(void *);
extern int D_00454948[];
extern void Thunk_func_0033B658(void *sp);
extern void Thunk_func_0033B670(void *sp);
extern void Forward33B658_33E678(void);
extern void Forward33B670_33E690(void);
extern void adxsjd_insert_proc(void *a);
extern void adxsjd_decode_exec(void *a);
extern void func_00326890(void *a);
extern void adxsjd_discard_proc(void *a);
extern void Obj0000_PostInc_D_003E3A80_338960(void);
extern void PS2RNA_ExecHndl(char *p);
extern void Obj0000_Decrement_D_003E3A80_338978(void);
extern void DTR_ExecServer(void);
extern void Forward332778_33B200(void);
extern int D_003E0710;
extern int D_003E0708;
extern char D_003E2B68[];
extern int GuardedCall_00329FD0_329F98();
extern long long func_0031DE10(long long a, long long b);
extern long long func_003B7FE0(long long a, long long b);
extern void adxsjd_decexec_start(void *a0);
extern void ADXB_ExecHndl(int a0);
extern void adxsjd_decexec_end(void *a0);
extern void func_00327230(void *a0);
extern void sfset_SetCondAll(int a0, int a1);
extern int Obj34D8_SetGlobalEE0B8_IfField48(void *a0);
extern void SFSET_SetCond(void *a0, int a1, int a2);
extern void sfset_SetUsrCond(void *a0, int a1, int a2);
extern int D_003EE0C0[];

__attribute__((section(".text.sftim_UpdateTime")))
void sftim_UpdateTime(int a0);

__attribute__((section(".text.func_0035CFC8")))
void func_0035CFC8(int a0);

__attribute__((section(".text.m2v_DecodePicAtr")))
int m2v_DecodePicAtr(int a0, int a1);

__attribute__((section(".text.LSC_Init")))
void LSC_Init(void);

__attribute__((section(".text.sfsee_IsAudioAnalyzing")))
int sfsee_IsAudioAnalyzing(int a0, int a1, int a2);


// src: GODHAND src/cod/003272c0.c SFH_AnlyElemLayer
int SFH_AnlyElemLayer(void *a0, int a1, int *a2) {
    int *s2;
    int s0;
    void *s1;
    int v0;
    int v1;
    s2 = a2;
    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (!s1) {
        return 0;
    }
    v0 = chkStmId(s0);
    if (v0 != 0xC0) {
        return 0;
    }
    v1 = *(unsigned char *)((char *)s1 + 0x19);
    if (v1 != 1) {
        return 0;
    }
    v1 = *(unsigned char *)((char *)s1 + 0x1A);
    *s2 = v1;
    return 1;
}

__attribute__((section(".text.func_00335980")))
void func_00335980(void *a0);

__attribute__((section(".text.sfsee_IsVideoAnalyzing")))
int sfsee_IsVideoAnalyzing(void *a0, int *a1, int *a2);

__attribute__((section(".text.MWRSC_RestoreRsc")))
void MWRSC_RestoreRsc(void);

__attribute__((section(".text.sfsee_UpdateEByteRate")))
void sfsee_UpdateEByteRate(int a0);

__attribute__((section(".text.mwsfsvr_StartSfd")))
void mwsfsvr_StartSfd(void *a0);

__attribute__((section(".text.sfset_IsCondValid")))
int sfset_IsCondValid(char *a0, int a1, int a2);

typedef struct {
    int start;
    int len;
} SfChunk;

typedef struct {
    int pos;            /* offset 0 = a0+0x18 */
    int next;           /* offset 4 = a0+0x1C */
} SfConti;

typedef struct {
    void *dummy0;
    void *buf;          /* offset 4 */
    int pad[4];
    SfConti conti;      /* offset 0x18 */
} SfBuf;

__attribute__((section(".text.sfbuf_ResetConti")))
void sfbuf_ResetConti(SfBuf *a0);

__attribute__((section(".text.MPV_GetCond")))
int MPV_GetCond(MpvHandle *hn, int id, int *val);

__attribute__((section(".text.sfmps_SetMvInf")))
void sfmps_SetMvInf(int *a0);

__attribute__((section(".text.htCiClose")))
void htCiClose(void *a0);

typedef int (*FN)(int, int);

__attribute__((section(".text.SFBUF_GetWTot")))
int SFBUF_GetWTot(int a0, int a1);

__attribute__((section(".text.sfmpv_ProcessAuxShc")))
void sfmpv_ProcessAuxShc(int a0);

__attribute__((section(".text.ADXSJD_ExecHndl")))
void ADXSJD_ExecHndl(void *a0);

__attribute__((section(".text.PS2RNA_ExecServer")))
void PS2RNA_ExecServer(void);

__attribute__((section(".text.func_0032F0D0")))
int func_0032F0D0(int *a0);

__attribute__((section(".text.UTY_MulDivRound64")))
long long UTY_MulDivRound64(long long a0, long long a1, long long a2);

__attribute__((section(".text.sfply_ChkBpa")))
int sfply_ChkBpa(char *a0);

__attribute__((section(".text.adxsjd_decode_exec")))
void adxsjd_decode_exec(void *a0);

__attribute__((section(".text.SFH_AnlyElemPicSz")))
int SFH_AnlyElemPicSz(void *a0, int a1, int *out1, int *out2);

__attribute__((section(".text.SFD_SetCond")))
int SFD_SetCond(void *a0, int a1, int a2);

__attribute__((section(".text.func_00334BD8")))
int func_00334BD8(int a0, int a1);
