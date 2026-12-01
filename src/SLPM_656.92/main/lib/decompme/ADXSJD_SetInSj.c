// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/Pt3cn): Pt3cn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define ADXB_SetAc3InSj func_00122B00
#define ADXB_SetAhxInSj func_00122CB0
#define SJ_INNER_NUM(bgn,end) ((end) - (bgn) + 1)
#define TARGET_PS2 1
#define TRUE (1)
#define SJ_OFF_LSB1(val) ((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val) ((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val) (((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB5(val) (((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val) (((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val) (((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val) ((((Uint32)(val)) >> (8)) << (8))
#define SJ_OFF_LSB(val,n) ((((Uint32)(val)) >> (n)) << (n))
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define _TYPEDEF_Sint32 
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define CRI_XPT_H 
#define SJ_LIN_DATA (1)
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define _TYPEDEF_Float16 
#define ADXSJD_MAX_OBJ 16
#define SJ_FORE_BND2(ptr) SJ_BACK_BND2( ((Uint32)(ptr)) + 1)
#define SJ_FORE_BND4(ptr) SJ_BACK_BND4( ((Uint32)(ptr)) + 3)
#define SJ_FORE_BND8(ptr) SJ_BACK_BND8( ((Uint32)(ptr)) + 7)
#define XPT_TGT_EE 
#define _TYPEDEF_Float64 
#define _TYPEDEF_Sint64 
#define SJ_DEFINED 
#define __STDC_HOSTED__ 0
#define SJCK_LEN_MAX (0x7fffffff)
#define SJUNI_MODE_JOIN (1)
#define SJ_OFF_LSB16(val) ((((Uint32)(val)) >> (16)) << (16))
#define SJ_RBF_H 
#define _TYPEDEF_Fixed32 
#define _TYPEDEF_Uint16 
#define _TYPEDEF_Uint32 
#define LIBADXE_STRUCTS_H 
#define _TYPEDEF_Uint64 
#define SJCK_DEFINED 
#define ADXSJD_DEFINED 
#define ADX_SJD_H 
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define M2CTX 1
#define _TYPEDEF_Uint8 
#define SJ_LIN_FREE (0)
#define SJ_UngetChunk(sj,id,ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_VOID_PTR(adr) ((void *)(adr))
#define SJ_ADR_BND32(adr) SJ_FORE_BND32(adr)
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define SJ_ERR_FATAL (-1)
#define SJ_BACK_BND16(ptr) SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define REINTERPRET_AS_U32(_num) (*(u32 *)&(_num))
#define SJ_BACK_BND32(ptr) SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define SJ_GetUuid(sj) (*(sj)->vtbl->GetUuid)(sj)
#define SJ_ERR_PRM (-3)
#define ADX_BSC_H 
#define _TYPEDEF_Sint8 
#define SJ_EntryErrFunc(sj,f,o) (*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define XPT_CCS_LEND 
#define uuid_t UUID
#define __mips64 1
#define SPR 0x70000000
#define _SJ_H_INCLUDED 
#define NULL 0
#define SJ_IsGetChunk(sj,id,nbyte,rbyte) (*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define SJ_FORE_BND16(ptr) SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_FORE_BND32(ptr) SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define __EE__ 
#define SJ_OFF_LSB4(val) (((Uint32)(val)) & (0xfffffff0))
#define FALSE (0)
#define SJ_GetNumData(sj,id) (*(sj)->vtbl->GetNumData)(sj, id)
#define SJUNI_MODE_SEPA (0)
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define SJUNI_CALC_WORK(nck) ((nck)*16)
#define TYPES_H 
#define _TYPEDEF_Char8 
#define ATTR_ALIGNED(value) 
#define NG (-1)
#define OK (0)
#define ON (1)
#define UUID_DEFINED 
#define SJ_PutChunk(sj,id,ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_IS_INNER(x,bgn,end) ( ((x) >= (bgn)) && ((x) <= (end)) )
#define _LANGUAGE_C 1
#define SJ_GET_ENDPOS(bgn,num) ((bgn) + (num) - 1)
#define SJ_VER "6.10"
#define SJ_ERR_INTERNAL (-2)
#define _MIPS_SZLONG 32
#define _TYPEDEF_Bool 
#define INCLUDE_ASM(FOLDER,NAME) 
#define SJ_SIZ_BND32(siz) ((siz) + 32)
#define SJ_BACK_BND2(ptr) SJ_VOID_PTR(SJ_OFF_LSB1(ptr))
#define SJ_BACK_BND4(ptr) SJ_VOID_PTR(SJ_OFF_LSB2(ptr))
#define SJ_BACK_BND8(ptr) SJ_VOID_PTR(SJ_OFF_LSB3(ptr))
typedef char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long long int64_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int size_t;
typedef char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef unsigned char Uint8;
typedef char Sint8;
typedef unsigned short Uint16;
typedef signed short Sint16;
typedef unsigned int Uint32;
typedef signed int Sint32;
typedef unsigned long Uint64;
typedef signed long Sint64;
typedef signed short Float16;
typedef float Float32;
typedef double Float64;
typedef signed long Fixed32;
typedef Sint32 Bool;
typedef char Char8;
typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;
typedef struct {
 Sint8 *data;
 Sint32 len;
} SJCK;
typedef struct {
 struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;
typedef struct _sj_vtbl {
 void (*QueryInterface)();
 void (*AddRef)();
 void (*Release)();
 void (*Destroy)(SJ sj);
 UUID *(*GetUuid)(SJ sj);
 void (*Reset)(SJ sj);
 void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
 void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
 void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
 Sint32 (*GetNumData)(SJ sj, Sint32 id);
 Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
 void (*EntryErrFunc)(SJ sj,
     void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;
typedef SJ_IF *SJIF;
void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);
void SJ_MakeTag(SJCK *ck, char *tag);
void SJ_GetTagContent(Sint8 *tag, SJCK *cko);
Sint8 *SJ_SearchTag(SJCK *cki, Char8 *kw, Char8 *endkw, SJCK *cko);
void SJRBF_Init(void);
void SJRBF_Finish(void);
SJ SJRBF_Create(Sint8 *buf, Sint32 bsize, Sint32 xsize);
void SJMEM_Init(void);
void SJMEM_Finish(void);
SJ SJMEM_Create(Sint8 *data, Sint32 bsize);
void SJUNI_Init(void);
void SJUNI_Finish(void);
SJ SJUNI_Create(Sint32 mode, Sint8 *work, Sint32 wksize);
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id);
Sint32 SJUNI_GetNumChainPool(SJ sj);
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
typedef struct {
    char pad0[0x3C];
} ADXPD_OBJ;
typedef ADXPD_OBJ *ADXPD;
typedef struct {
    char pad0[0x10];
} ADXB_UNK_1;
typedef struct {
               Sint16 unk0;
               char pad2[2];
               Sint32 unk4;
               ADXPD adxpd;
               char padC[2];
               Sint8 unkE;
               char padF[5];
               Sint32 unk14;
               Sint32 unk18;
               char pad1C[0x1C];
               Sint32 unk38;
               Sint32 unk3C;
               Sint32 unk40;
               Sint32 unk44;
               char pad48[0x30];
               Sint32 (*get_wr)(void *, Sint32 *, Sint32 *, Sint32 *);
               void *object;
               Sint32 unk80;
               Sint32 unk84;
               Sint32 unk88;
               Sint32 unk8C;
               char pad90[8];
               Sint16 unk98;
               Sint16 unk9A;
               char pad9C[0x12];
               Sint32 unkB0;
               char padB4[8];
               Sint32 unkBC;
               char padC0[8];
               Sint32 unkC8;
               ADXB_UNK_1 adxb_unk_1;
               Sint16 unkDC;
               Sint16 unkDE;
               Sint16 unkE0;
               char padE2[2];
               Sint32 unkE4;
               char padE8[8];
} ADXB_OBJ;
typedef ADXB_OBJ *ADXB;
typedef struct {
    Sint8 used;
    Sint8 state;
    Sint8 maxnch;
    Sint8 unk3;
    ADXB adxb;
    SJ unk8;
    SJ sjo[2];
    Char8 pad14[8];
    SJCK chunks[2];
    Sint32 unk2C;
    Sint32 unk30;
    Sint32 unk34;
    Sint32 unk38;
    Sint32 unk3C;
    Sint32 unk40;
    Sint32 unk44;
    Sint32 unk48;
    Sint32 unk4C;
    Sint32 unk50;
    Sint32 unk54;
    Char8 pad58[64];
    Sint32 unk98;
    Sint32 lnkflg;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;
typedef struct {
               Char8 pad0[1];
               Sint8 unk1;
               Sint8 unk2;
               Char8 pad3[1];
               SJ unk4[1];
               Char8 pad8[4];
               SJ unkC[1];
               Char8 pad10[4];
               Sint32 unk14[6];
               Sint32 unk2C;
} ADXAMP_OBJ;
typedef ADXAMP_OBJ *ADXAMP;
void ADXB_Init();
void ADXB_Destroy(ADXB);
void ADXB_Stop(ADXB);
Sint32 ADXB_GetSfreq(ADXB adxb);
Sint32 ADXB_GetNumChan(ADXB adxb);
Sint32 ADXB_GetOutBps(ADXB adxb);
Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);
Sint32 ADXB_GetAinfLen(ADXB adxb);
Sint16 ADXB_GetDefOutVol(ADXB adxb);
void ADXB_EntryGetWrFunc(ADXB adxb, Sint32 (*get_wr)(void *, Sint32 *, Sint32 *, Sint32 *), void *object);
ADXSJD ADXSJD_Create(SJ, Sint32, SJ *);
void ADXSJD_Start(ADXSJD);
void ADXSJD_Stop(ADXSJD);
Sint32 ADXSJD_GetDecNumSmpl(ADXSJD);
Sint32 ADXSJD_GetOutBps(ADXSJD);
Sint32 ADXSJD_GetSfreq(ADXSJD);
Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD);
Sint32 ADXSJD_GetOutBps(ADXSJD);
Sint32 ADXSJD_GetSfreq(ADXSJD);
Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD);
Sint32 ADXSJD_GetDefOutVol(ADXSJD);
void ADXSJD_SetLnkSw(ADXSJD sjd, Sint32 sw);
Sint32 SJRBF_GetBufPtr(SJ sj);
Sint32 SJRBF_GetBufSize(SJ sj);
Sint32 SJRBF_GetXtrSize(SJ sj);
extern ADXSJD_OBJ adxsjd_obj[16];
Sint32 adxsjd_get_wr(ADXSJD sjd, Sint32 *arg1, Sint32 *arg2, Sint32 *arg3);
void ADXB_SetAhxInSj(ADXB adxb, void* p);
void ADXB_SetAc3InSj(ADXB adxb, void* p);
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj);
// src: DECOMPME Pt3cn.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD_OBJ* sjd, SJ_OBJ* sj) {
    sjd->unk8 = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}
