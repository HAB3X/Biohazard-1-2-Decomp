// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00349e30.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define SFD_SetOutVol CFT_MakeYcc422ColAdjTbl
#define func_0036CA38 sfxcnv_MakeYuv422ColAdjTbl

extern void func_00349E48(void);
extern void sfbuf_InitSjUuid(void);
extern void func_0034E1F0(void);
extern void func_0034DD70(void);
extern void MPS_Destroy(void);
extern void func_00350718(void);
extern void MPV_Destroy(void);
extern void SFTIM_VbIn(void);
extern void SFTIM_GetTime(void);
extern void SUD_Init(void);
extern void SUD_Finish(void);
extern void func_0035FEA8(void);
extern void sfxzmv_MakeOrgZ32TblByDirect(void);
extern void func_00368E80(void);
extern void func_0036CCF0(void);
extern int func_0036CD18(int);
extern void func_0036CA68(void);
extern void AC3CNV_TermSupply(void);
extern void Forward33B568_33B658(void);
extern void Forward33B5C8_33B670(void);
extern int func_0034C2D0(int a0, int a1, int a2, int a3);
extern int func_0034C3A8(int a0, int a1, int a2, int a3);
extern void func_0036CD48(void *a0);
extern void SFD_SetOutVol(int a0, int a1);
extern void func_0033F130(void *a0);

__attribute__((section(".text.func_00349E30")))
void func_00349E30(void);

__attribute__((section(".text.func_0034BA68")))
void func_0034BA68(void);

__attribute__((section(".text.func_0034E1D8")))
void func_0034E1D8(void);

__attribute__((section(".text.func_0034FE78")))
void func_0034FE78(void);

__attribute__((section(".text.Tramp_MPS_Destroy_34FEE0")))
void Tramp_MPS_Destroy_34FEE0(void);

__attribute__((section(".text.func_00350700")))
void func_00350700(void);

__attribute__((section(".text.func_00354D68")))
void func_00354D68(void);

__attribute__((section(".text.func_00357240")))
void func_00357240(void);

__attribute__((section(".text.func_0035AB80")))
void func_0035AB80(void);

__attribute__((section(".text.func_0035FE60")))
void func_0035FE60(void);

__attribute__((section(".text.func_0035FE78")))
void func_0035FE78(void);

__attribute__((section(".text.SFXZ_Init")))
void SFXZ_Init(void);

__attribute__((section(".text.func_00360280")))
void func_00360280(void);

__attribute__((section(".text.func_00368E68")))
void func_00368E68(void);

__attribute__((section(".text.func_0036C658")))
void func_0036C658(void);

__attribute__((section(".text.func_0036C670")))
int func_0036C670(int a0);

__attribute__((section(".text.SFXA_Init")))
void SFXA_Init(void);

__attribute__((section(".text.func_003B9D30")))
void func_003B9D30(void);

__attribute__((section(".text.func_003B9DB0")))
void func_003B9DB0(void);

__attribute__((section(".text.func_003B9DC8")))
void func_003B9DC8(void);

__attribute__((section(".text.sfadxt_GetTermSrc")))
int sfadxt_GetTermSrc(int *a0);

__attribute__((section(".text.sfadxt_GetTermDst")))
int sfadxt_GetTermDst(int *a0);

__attribute__((section(".text.func_0034C2A0")))
int func_0034C2A0(int a0, int a1, int a2);

__attribute__((section(".text.func_0034C378")))
int func_0034C378(int a0, int a1, int a2);

__attribute__((section(".text.SFBUF_RingAddRead")))
void SFBUF_RingAddRead(int a0, int a1, int a2);

__attribute__((section(".text.sfmpv_GetTermDst")))
int sfmpv_GetTermDst(int *a0);

__attribute__((section(".text.sfmpv_GetTermSrc")))
int sfmpv_GetTermSrc(int *a0);

__attribute__((section(".text.func_00357490")))
int func_00357490(int a0);

__attribute__((section(".text.func_003587D0")))
int func_003587D0(int a0);

__attribute__((section(".text.func_0036C688")))
void func_0036C688(char *a0);


// src: GODHAND src/cod/00349e30.c func_0036CA38
void func_0036CA38(int *a0, int a1) { SFD_SetOutVol(*(int *)((char *)a0 + 0x3C), a1); }

__attribute__((section(".text.func_003B9D48")))
void func_003B9D48(void *a0, void *a1);
