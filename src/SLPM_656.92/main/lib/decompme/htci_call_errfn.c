// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/zbeIC): zbeIC.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define dvci_call_errfn htci_call_errfn
#define dvg_ci_err_func htg_ci_err_func
#define dvg_ci_err_obj htg_ci_err_obj
#define SIF_INIT (1 << 0)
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
#define SIF_TO_EE 0x1
#define SIF_TO_IO 0x1
#define SIF_DMA_SPR 0x8
#define SJ_OFF_LSB(val,n) ((((Uint32)(val)) >> (n)) << (n))
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define SIF_CMD_FLG (1 << 17)
#define _TYPEDEF_Sint32 
#define SIF_DBG_2 (1 << 3)
#define SIF_DBG_3 (1 << 4)
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define CRI_XPT_H 
#define SJ_LIN_DATA (1)
#define LSC_MAX_OBJ 16
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define _TYPEDEF_Float16 
#define SIF_MSFLG 0x3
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
#define _TYPEDEF_Fixed32 
#define _TYPEDEF_Uint16 
#define _TYPEDEF_Uint32 
#define LIBADXE_STRUCTS_H 
#define LSC_MAX_STM 16
#define _TYPEDEF_Uint64 
#define SJCK_DEFINED 
#define ADXSJD_DEFINED 
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define M2CTX 1
#define S32_MAX 0x7FFFFFFF
#define _TYPEDEF_Uint8 
#define SJ_LIN_FREE (0)
#define SJ_UngetChunk(sj,id,ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define S32_INCREMENT_WRAPAROUND(val) (((val) != S32_MAX) ? ((val) + 1) : 0)
#define SJ_VOID_PTR(adr) ((void *)(adr))
#define SIF_FROM_IOP 0x0
#define _SIF_H_DEFS 
#define SJ_ADR_BND32(adr) SJ_FORE_BND32(adr)
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define SJ_ERR_FATAL (-1)
#define SJ_BACK_BND16(ptr) SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define REINTERPRET_AS_U32(_num) (*(u32 *)&(_num))
#define SJ_BACK_BND32(ptr) SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define SIF_MSCOM 0x1
#define SIF_INIT2 (1 << 1)
#define SJ_GetUuid(sj) (*(sj)->vtbl->GetUuid)(sj)
#define SJ_ERR_PRM (-3)
#define SIF_DMA_ERT 0x40
#define _TYPEDEF_Sint8 
#define SJ_EntryErrFunc(sj,f,o) (*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define SIF_TO_IOP 0x1
#define SIF_SMFLG 0x4
#define XPT_CCS_LEND 
#define uuid_t UUID
#define SIF_DMA_TAG 0x20
#define SIF_DMA_INT 0x2
#define __mips64 1
#define SPR 0x70000000
#define SIF_FROM_EE 0x0
#define _SJ_H_INCLUDED 
#define NULL 0
#define ADXSTM_DEFINED 
#define SIF_FROM_IO 0x0
#define SJ_IsGetChunk(sj,id,nbyte,rbyte) (*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define SJ_FORE_BND16(ptr) SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_FORE_BND32(ptr) SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define SIF_DMA_INT_I 0x2
#define SIF_DMA_INT_O 0x4
#define __EE__ 
#define SJ_OFF_LSB4(val) (((Uint32)(val)) & (0xfffffff0))
#define FALSE (0)
#define SIF_DMA_BSN 0x10
#define SJ_GetNumData(sj,id) (*(sj)->vtbl->GetNumData)(sj, id)
#define SJUNI_MODE_SEPA (0)
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define SJUNI_CALC_WORK(nck) ((nck)*16)
#define SIF_SMCOM 0x2
#define TYPES_H 
#define _TYPEDEF_Char8 
#define ATTR_ALIGNED(value) 
#define ADXRNA_DEFINED 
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
#define SIF_DBG_1 (1 << 2)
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
extern void sceSifAcceptData(void);
extern void sceSifInit(void);
extern void sceSifSetDChain(void);
extern void isceSifSetDChain(void);
typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;
extern unsigned int sceSifSetDma(sceSifDmaData *sdd, int len);
extern unsigned int isceSifSetDma(sceSifDmaData *sdd, int len);
extern int sceSifDmaStat(unsigned int id);
extern int isceSifDmaStat(unsigned int id);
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
    SJ sji;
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
typedef struct {
    Sint8 used;
    char pad1[3];
    Sint32 unk4;
    SJ unk8;
    Sint32 unkC;
    SJCK chunk;
} PS2PSJ_OBJ;
typedef PS2PSJ_OBJ *PS2PSJ;
typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    SJ unk4;
    SJ unk8;
    SJCK unkC;
    SJCK unk14;
    char pad1C[16];
    Sint32 unk2C;
    Sint32 unk30;
    Sint32 unk34;
    Sint32 unk38;
    Sint32 unk3C;
} DTR_OBJ;
typedef DTR_OBJ *DTR;
typedef struct {
    Sint8 used;
    Sint32 maxnch;
    PS2PSJ psj[2];
    DTR dtr[2];
    SJ sjo[2];
    Sint32 unk20;
    Sint32 unk24;
    Sint32 unk28;
    Sint32 unk2C;
    Sint8 unk30;
    Sint8 unk31;
    Sint8 num_chan;
    Sint8 unk33;
    Sint32 sfreq;
    Sint32 unk38;
    Sint32 out_vol;
    Sint32 unk40;
    Sint32 pan[2];
    Sint32 unk4C[2];
    Sint32 unk54;
    Sint32 unk58;
    Sint8 unk5C;
    Sint8 unk5D;
    Sint8 unk5E;
    Sint8 unk5F;
    char pad60[4];
} ADXRNA_OBJ;
typedef ADXRNA_OBJ *ADXRNA;
typedef void (*RcvCbf)(void *, void *, Sint32);
typedef void (*SndCbf)(void *, void *, Sint32);
typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    Sint8 unk3;
    Sint32 unk4;
    Sint32 unk8;
    void *unkC;
    Sint32 unk10;
    Sint32 *unk14;
    void *unk18;
    Sint32 unk1C;
    RcvCbf rcvcbf;
    Sint32 unk24;
    SndCbf sndcbf;
    Sint32 unk2C;
    sceSifDmaData dma_data;
    Sint32 unk40;
} DTX_OBJ;
typedef DTX_OBJ *DTX;
typedef struct {
    Sint8 unk0;
    Sint8 stat;
    Sint8 read_flg;
    Sint8 unk3;
    SJ sj;
    Sint32 cvfs;
    Sint32 unkC;
    Sint32 file_len;
    Sint32 file_sct;
    Sint32 unk18;
    Sint32 unk1C;
    Sint32 unk20;
    SJCK unk24;
    Sint32 req_rd_size;
    Sint32 eos;
    Uint32 unk34;
    void (*eos_callback)(void *);
    void *eos_callback_context;
    Sint32 unk40;
    Sint8 pause;
    Sint8 unk45;
    Sint8 unk46;
    Sint8 unk47;
    Sint8 unk48;
    Sint8 unk49;
    char pad4A[6];
    const Char8 *fname;
    void *dir;
    Sint32 cur_ofst;
    Uint32 unk5C;
} ADXSTM_OBJ;
typedef ADXSTM_OBJ *ADXSTM;
typedef struct {
    Sint32 id;
    const Char8 *fname;
    Sint32 unk8;
    void *dir;
    Sint32 unk10;
    Sint32 unk14;
    Sint32 stat;
    Sint32 rd_sct;
} LSC_STM;
typedef struct {
    Sint8 used;
    Sint8 stat;
    Sint8 unk2;
    Sint8 lp_flg;
    Sint8 unk4;
    SJ sj;
    Sint32 unkC;
    Sint32 unk10;
    Sint32 flow_limit;
    Sint32 unk18;
    Sint32 last_stm_index;
    Sint32 unk20;
    Sint32 num_stm;
    ADXSTM stm_hndl;
    Sint32 unk2C;
    char pad30[4];
    Sint32 unk34;
    LSC_STM stm[16];
} LSC_OBJ;
typedef LSC_OBJ *LSC;
typedef struct {
               void (*ExecServer)();
               void (*EntryErrFunc)();
               Sint32 (*GetFileSize)();
               void (*unkC)();
               Sint32 (*Open)(Char8 *device_name, void *, Sint32);
               void (*Close)(Sint32);
               Sint32 (*Seek)(Sint32);
               Sint32 (*Tell)(Sint32);
               Sint32 (*ReqRd)(Sint32);
               void (*unk24)();
               void (*StopTr)();
               Sint32 (*GetStat)(Sint32);
               void (*GetSctLen)();
               void (*unk34)();
               void (*GetNumTr)();
               void (*unk3C)();
               void (*IsExistFile)();
               void (*unk44)();
               void (*unk48)();
               void (*unk4C)();
               void (*unk50)();
               void (*unk54)();
               void (*unk58)();
               void (*unk5C)();
               Sint32 (*OptFn1)();
               void (*unk64)();
} CVFSDevice;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
extern ;
CVFSDevice* dvCiGetInterface();
extern void (*dvg_ci_err_func)(void*, const Char8*, void*);
extern void* dvg_ci_err_obj;

// src: DECOMPME zbeIC.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg) {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}
