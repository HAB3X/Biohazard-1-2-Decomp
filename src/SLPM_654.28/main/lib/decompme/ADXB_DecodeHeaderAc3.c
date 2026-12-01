// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/vJ0yf): vJ0yf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define SCECdErCMD 0x10
#define SIF_INIT (1 << 0)
#define SJ_INNER_NUM(bgn,end) ((end) - (bgn) + 1)
#define CdlDataEnd 0x04
#define TARGET_PS2 1
#define SCECdErFAIL -1
#define TRUE (1)
#define SCECdErNORDY 0x13
#define SCECdErCUD 0x14
#define _LIBCDVD_H 
#define SJ_OFF_LSB1(val) ((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val) ((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val) (((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB5(val) (((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val) (((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val) (((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val) ((((Uint32)(val)) >> (8)) << (8))
#define SIF_TO_EE 0x1
#define SJX_MAX_OBJ 32
#define SIF_TO_IO 0x1
#define SCECdPSCD 0x10
#define SCECdErREADCF 0xfd
#define SCECdCDDA 0xfd
#define SCECdPSCDDA 0x11
#define SCECdErEOM 0x32
#define SCECdUNKNOWN 0x05
#define SIF_DMA_SPR 0x8
#define SJ_OFF_LSB(val,n) ((((Uint32)(val)) >> (n)) << (n))
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define SIF_CMD_FLG (1 << 17)
#define SCECdNoWriteBackDCache 0x00000002
#define _TYPEDEF_Sint32 
#define SIF_DBG_2 (1 << 3)
#define SIF_DBG_3 (1 << 4)
#define SCECdStatEmg 0x20
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define CRI_XPT_H 
#define SJ_LIN_DATA (1)
#define SCECdStatSeek 0x12
#define LSC_MAX_OBJ 16
#define SCECdSpinMax 0
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define SCECdINoD 0x01
#define SCECdStatSpin 0x02
#define SCECdErSFRMTNG 0x38
#define _TYPEDEF_Float16 
#define SIF_MSFLG 0x3
#define SJ_FORE_BND2(ptr) SJ_BACK_BND2( ((Uint32)(ptr)) + 1)
#define SJ_FORE_BND4(ptr) SJ_BACK_BND4( ((Uint32)(ptr)) + 3)
#define SJ_FORE_BND8(ptr) SJ_BACK_BND8( ((Uint32)(ptr)) + 7)
#define SCECdIllegalMedia 0xff
#define XPT_TGT_EE 
#define _TYPEDEF_Float64 
#define SCECdTrayOpen 0
#define _TYPEDEF_Sint64 
#define SJ_DEFINED 
#define __STDC_HOSTED__ 0
#define SCECdStatPause 0x0a
#define SJCK_LEN_MAX (0x7fffffff)
#define CdlDataReady 0x01
#define SJUNI_MODE_JOIN (1)
#define SCECdNotReady 0x06
#define SJ_OFF_LSB16(val) ((((Uint32)(val)) >> (16)) << (16))
#define _TYPEDEF_Fixed32 
#define SCECdStatStop 0x00
#define _TYPEDEF_Uint16 
#define CdlMAXDIR 128
#define _TYPEDEF_Uint32 
#define SCECdEXIT 0x05
#define LIBADXE_STRUCTS_H 
#define LSC_MAX_STM 16
#define ADX_BAHX_H 
#define ALIGN_UP(x,a) (((x) + ((a) - 1)) & ~((a) - 1))
#define SCECdGDTFUNCFAIL (-1)
#define _TYPEDEF_Uint64 
#define SJCK_DEFINED 
#define SCECdFuncRead 1
#define STMBLK 1
#define SCECdFuncStandby 5
#define ADXSJD_DEFINED 
#define SCECdErABRT 0x01
#define CdlNoIntr 0x00
#define SCE_CdSTREAM 0x40000000
#define SCECdErREAD 0x30
#define SCECdDVDV 0xfe
#define SCECdErOPENS 0x11
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define M2CTX 1
#define SCECdSpinX1 2
#define S32_MAX 0x7FFFFFFF
#define _TYPEDEF_Uint8 
#define SCECdPS2CD 0x12
#define SJ_LIN_FREE (0)
#define SJ_UngetChunk(sj,id,ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define S32_INCREMENT_WRAPAROUND(val) (((val) != S32_MAX) ? ((val) + 1) : 0)
#define SCECdErNO 0x00
#define btoi(b) ((b) / 16 * 10 + (b) % 16)
#define CdlMAXLEVEL 8
#define SCECdSpinStm 0
#define SCECdSpinNom 1
#define SCECdTrayClose 1
#define SJ_VOID_PTR(adr) ((void *)(adr))
#define SIF_FROM_IOP 0x0
#define _SIF_H_DEFS 
#define SJ_ADR_BND32(adr) SJ_FORE_BND32(adr)
#define SCECdFuncSeek 4
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define SJ_ERR_FATAL (-1)
#define SJ_BACK_BND16(ptr) SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define REINTERPRET_AS_U32(_num) (*(u32*)&(_num))
#define SJ_BACK_BND32(ptr) SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define CdlAcknowledge 0x03
#define SIF_MSCOM 0x1
#define SIF_INIT2 (1 << 1)
#define SJ_GetUuid(sj) (*(sj)->vtbl->GetUuid)(sj)
#define SJ_ERR_PRM (-3)
#define SIF_DMA_ERT 0x40
#define ADX_BSC_H 
#define _TYPEDEF_Sint8 
#define SCECdErNODISC 0x12
#define SJ_EntryErrFunc(sj,f,o) (*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define SCECdErPRM 0x22
#define SIF_TO_IOP 0x1
#define SIF_SMFLG 0x4
#define STMNBLK 0
#define XPT_CCS_LEND 
#define uuid_t UUID
#define SIF_DMA_TAG 0x20
#define SCECdTrayCheck 2
#define SCECdNODISC 0x00
#define SIF_DMA_INT 0x2
#define SCECdFuncGetToc 3
#define __mips64 1
#define SCECdSpinDvdDL0 0
#define SCECdDETCT 0x01
#define CdlDiskError 0x05
#define SPR 0x70000000
#define SCECdErILI 0x21
#define SIF_FROM_EE 0x0
#define _SJ_H_INCLUDED 
#define SCECdFuncStop 6
#define NULL 0
#define SCECdErIPI 0x20
#define ADXSTM_DEFINED 
#define SIF_FROM_IO 0x0
#define SJ_IsGetChunk(sj,id,nbyte,rbyte) (*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define SCECdErTRMOPN 0x31
#define CdlMAXFILE 64
#define SJ_FORE_BND16(ptr) SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SCECdSecS2328 1
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_FORE_BND32(ptr) SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define SIF_DMA_INT_O 0x4
#define SIF_DMA_INT_I 0x2
#define SCECdSecS2340 2
#define CdlMAXTOC 100
#define SCECdSecS2352 0
#define __EE__ 
#define SJ_OFF_LSB4(val) (((Uint32)(val)) & (0xfffffff0))
#define FALSE (0)
#define SIF_DMA_BSN 0x10
#define SJ_GetNumData(sj,id) (*(sj)->vtbl->GetNumData)(sj, id)
#define SCECdFuncPause 7
#define SJUNI_MODE_SEPA (0)
#define SCECdStatRead 0x06
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define SJUNI_CALC_WORK(nck) ((nck)*16)
#define SIF_SMCOM 0x2
#define TYPES_H 
#define DVG_CI_MAX_OBJ 40
#define _TYPEDEF_Char8 
#define ATTR_ALIGNED(value) 
#define ADXRNA_DEFINED 
#define NG (-1)
#define SCECdNoCheckReady 0x00000001
#define OK (0)
#define ON (1)
#define SCECdFuncReadCDDA 2
#define UUID_DEFINED 
#define SCECdPS2DVD 0x14
#define SCECdINIT 0x00
#define SCECdSecS2048 0
#define SCECdIllgalMedia 0xff
#define SJ_PutChunk(sj,id,ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SCECdCD 1
#define SJ_IS_INNER(x,bgn,end) ( ((x) >= (bgn)) && ((x) <= (end)) )
#define SCECdErREADCFR 0xfe
#define _LANGUAGE_C 1
#define SJ_GET_ENDPOS(bgn,num) ((bgn) + (num) - 1)
#define SJ_VER "6.10"
#define SCECdPS2CDDA 0x13
#define SJ_ERR_INTERNAL (-2)
#define SCE_CdCACHE 0x10000000
#define itob(i) ((i) / 10 * 16 + (i) % 10)
#define _MIPS_SZLONG 32
#define SCECdComplete 0x02
#define _TYPEDEF_Bool 
#define INCLUDE_ASM(FOLDER,NAME) 
#define SCECdDVD 2
#define SIF_DBG_1 (1 << 2)
#define SJ_SIZ_BND32(siz) ((siz) + 32)
#define SCECdFuncBreak 8
#define SJ_BACK_BND2(ptr) SJ_VOID_PTR(SJ_OFF_LSB1(ptr))
#define SJ_BACK_BND4(ptr) SJ_VOID_PTR(SJ_OFF_LSB2(ptr))
#define SJ_BACK_BND8(ptr) SJ_VOID_PTR(SJ_OFF_LSB3(ptr))
#define SCECdStatShellOpen 0x01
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
typedef s32 intptr_t;
typedef u32 uintptr_t;
typedef s32 ptrdiff_t;
typedef s32 strlen_t;
typedef s32 ssize_t;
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
typedef void (*CdlCB)(u_char, u_char*);
typedef struct {
    u_char trycount;
    u_char spindlctrl;
    u_char datapattern;
    u_char pad;
} sceCdRMode;
typedef struct {
    u_char minute;
    u_char second;
    u_char sector;
    u_char track;
} sceCdlLOCCD;
typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;
typedef struct {
    u_char stat;
    u_char second;
    u_char minute;
    u_char hour;
    u_char pad;
    u_char day;
    u_char month;
    u_char year;
} sceCdCLOCK;
typedef struct {
    u_int bufmax;
    u_int bankmax;
    u_int iop_bufaddr;
} sceCdStmInit;
sceCdlLOCCD* sceCdIntToPos(int i, sceCdlLOCCD* p);
int sceCdPosToInt(sceCdlLOCCD* p);
int sceCdSearchFile(sceCdlFILE* fp, const char* name);
int sceCdLayerSearchFile(sceCdlFILE* fp, const char* name, int layer);
int sceCdRead(u_int lbn, u_int sectors, void* buf, sceCdRMode* mode);
int sceCdReadIOPm(u_int lbn, u_int sectors, void* buf, sceCdRMode* mode);
int sceCdReadChain(u_int* read_tag, sceCdRMode* mode);
int* sceCdCallback(void (*func)(int));
int* sceCdPOffCallback(void (*func)(void*), void* addr);
int sceCdTrayReq(int param, u_int* traychk);
u_int sceCdGetReadPos(void);
int sceCdSync(int mode);
int sceCdInit(int init_mode);
int sceCdInitEeCB(int cb_prio, void* stack_addr, int stack_size);
int sceCdDiskReady(int mode);
int sceCdGetError(void);
int sceCdGetDiskType(void);
int sceCdGetDiskType2(void);
int sceCdStatus(void);
int sceCdBreak(void);
int sceCdGetToc(u_char* toc);
int sceCdSeek(u_int lbn);
int sceCdStandby(void);
int sceCdStop(void);
int sceCdPause(void);
int sceCdStInit(u_int bufmax, u_int bankmax, u_int iop_bufaddr);
int sceCdStStart(u_int lbn, sceCdRMode* mode);
int sceCdStSeek(u_int lbn);
int sceCdStSeekF(u_int lbn);
int sceCdStStop(void);
int sceCdStRead(u_int size, u_int* buf, u_int mode, u_int* err);
int sceCdStPause(void);
int sceCdStResume(void);
int sceCdStStat(void);
int sceCdReadClock(sceCdCLOCK* rtc);
int sceCdMmode(int media);
int sceCdChangeThreadPriority(int prio);
int sceCdPowerOff(int* stat);
u_int sceCdSetEEReadMode(u_int mode);
int sceCdReadDvdDualInfo(int* on_dual, u_int* layer1_start);
void* sceCdGetErxEntries(void);
int sceCdDriveCheckForErxLoading(int* rdy, u_int* dtype);
int sceCdReadCDDA(u_int lbn, u_int sectors, void* buf, sceCdRMode* mode);
int sceCdCtrlADout(int param, int* stat);
int sceCddaStInit(u_int bufmax, u_int bankmax, u_int iop_bufaddr, int datapattern);
int sceCddaStStart(u_int lbn, sceCdRMode* mode);
int sceCddaStSeek(u_int lbn);
int sceCddaStSeekF(u_int lbn);
int sceCddaStStop(void);
int sceCddaStRead(u_int size, u_int* buf, u_int mode, u_int* err);
int sceCddaStStat(void);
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
extern unsigned int sceSifSetDma(sceSifDmaData* sdd, int len);
extern unsigned int isceSifSetDma(sceSifDmaData* sdd, int len);
extern int sceSifDmaStat(unsigned int id);
extern int isceSifDmaStat(unsigned int id);
typedef struct {
               Sint16 unk0;
               Sint16 unk2;
               Sint16 unk4;
               Sint16 unk6;
} ADXPD_OBJ_SUB;
typedef struct {
               Sint32 used;
               Sint32 unk4;
               Sint32 mode;
               Sint32 stat;
               Sint32 num_blk;
               Sint32 unk14;
               Sint32 unk18;
               Sint32 unk1C;
               Sint32 unk20;
               Sint32 unk24;
               ADXPD_OBJ_SUB unk28;
               Sint16 unk30;
               Sint16 unk32;
               Sint16 unk34;
               Sint16 unk36;
               Sint16 unk38;
               Sint16 unk3A;
} ADXPD_OBJ;
typedef ADXPD_OBJ* ADXPD;
typedef struct {
    char pad0[0x10];
} ADX_UNK;
typedef struct {
               Sint32 unk0;
               Sint32 unk4;
               Sint32 unk8;
               Sint32 unkC;
               Sint32 unk10;
               void* unk14;
               Sint32 unk18;
               Sint32 unk1C;
               Sint32 unk20;
               Sint32 unk24;
               Sint32 unk28;
} ADXB_UNK;
typedef struct {
               Sint16 unk0;
               Sint16 unk2;
               Sint32 stat;
               ADXPD adxpd;
               Sint8 encoding_type;
               Sint8 sample_bitdepth;
               Sint8 channel_count;
               Sint8 block_size;
               Sint32 samples_per_block;
               Sint32 sample_rate;
               Sint32 total_samples;
               Sint16 unk1C;
               char pad1E[2];
               Sint32 unk20;
               Sint16 unk24;
               Sint16 unk26;
               Sint32 unk28;
               Sint32 unk2C;
               Sint32 unk30;
               Sint32 unk34;
               Sint32 unk38;
               void* unk3C;
               Sint32 unk40;
               Sint32 unk44;
               ADXB_UNK unk48;
               Sint32 unk74;
               void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*);
               void* object;
               void (*add_wr)(void*, Sint32, Sint32);
               Sint32 unk84;
               Sint32 unk88;
               Sint32 unk8C;
               Sint32 dec_num_sample;
               Sint32 dec_data_len;
               Sint16 format;
               Sint16 unk9A;
               Sint16 unk9C;
               Sint16 unk9E;
               Sint16 unkA0;
               Sint16 unkA2;
               Sint16 unkA4;
               Sint16 unkA6;
               Sint16 unkA8;
               Sint16 unkAA;
               Sint16 unkAC;
               Sint16 unkAE;
               Sint32 unkB0;
               Sint32 ahx_dec_samples;
               Sint32 ahx_dec_frames;
               Sint32 unkBC;
               Sint32 ac3_dec_samples;
               Sint32 ac3_dec_frames;
               Sint32 unkC8;
               ADX_UNK unkCC;
               Sint16 unkDC;
               Sint16 unkDE[2];
               char padE2[2];
               Sint32 unkE4;
               char padE8[8];
} ADXB_OBJ;
typedef ADXB_OBJ* ADXB;
typedef struct {
    Sint8 used;
    Sint8 state;
    Sint8 maxnch;
    Sint8 unk3;
    ADXB adxb;
    SJ sji;
    SJ sjo[2];
    SJCK unk14;
    SJCK chunks[2];
    Sint32 unk2C;
    Sint32 unk30;
    Sint32 unk34;
    Sint32 unk38;
    Sint32 trap_num_samples;
    Sint32 trap_count;
    Sint32 trap_dt_len;
    void (*trap_func)(void*);
    void* trap_obj;
    void (*flt_func)(void*, Sint32, Sint8*, Sint32);
    void* flt_obj;
    Sint8 unk58[0x40];
    Sint32 unk98;
    Sint32 lnkflg;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ* ADXSJD;
typedef struct {
               Sint8 used;
               Sint8 unk1;
               Sint8 unk2;
               Char8 pad3[1];
               SJ unk4[2];
               SJ unkC[2];
               Sint32 ExtractNumSmpl[2];
               Sint32 unk1C;
               Sint32 Sfreq;
               Float32 FrmLen;
               Float32 FrmPrd;
               Sint32 unk2C;
} ADXAMP_OBJ;
typedef ADXAMP_OBJ* ADXAMP;
typedef struct {
    Sint32 unk0;
    SJ sj;
} SJX_UNK_0;
typedef struct {
    Sint8 unk0;
    Sint8 id;
    Sint16 unk2;
    SJX_UNK_0* unk4;
    SJCK chunk;
} SJX_UNK_1;
typedef struct {
    Sint32 count;
    Sint32 reserved4;
    Sint32 reserved8;
    Sint32 reservedC;
    SJX_UNK_1 items[0];
} SJX_UNK_2;
typedef struct {
    Sint8 used;
    Sint8 unk1;
    Sint16 unk2;
    SJ sj;
    void* unk8;
    Sint32 unkC;
    SJX_UNK_0* unk10;
} SJX_OBJ;
typedef SJX_OBJ* SJX;
typedef struct {
    Sint8 used;
    char pad1[3];
    void* unk4;
    SJ unk8;
    SJX unkC;
    SJCK chunk;
} PS2PSJ_OBJ;
typedef PS2PSJ_OBJ* PS2PSJ;
typedef struct {
               Sint8 unk0;
               Sint8 unk1;
               Sint8 unk2;
               SJ unk4;
               SJ unk8;
               SJCK unkC;
               SJCK unk14;
               sceSifDmaData dma_data;
               Sint32 unk2C;
               Sint32 unk30;
               Sint32 unk34;
               Sint32 unk38;
               Sint32 unk3C;
} DTR_OBJ;
typedef DTR_OBJ* DTR;
typedef struct {
    Sint8 used;
    Sint32 maxnch;
    PS2PSJ psj[2];
    DTR dtr[2];
    SJ sjo[2];
    void* unk20;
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
typedef ADXRNA_OBJ* ADXRNA;
typedef void (*RcvCbf)(void*, void*, Sint32);
typedef void (*SndCbf)(void*, void*, Sint32);
typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    Sint8 unk3;
    void* unk4;
    Sint32 unk8;
    void* unkC;
    Sint32 unk10;
    Sint32* unk14;
    void* unk18;
    Sint32 unk1C;
    RcvCbf rcvcbf;
    void* rcvcbf_obj;
    SndCbf sndcbf;
    void* sndcbf_obj;
    sceSifDmaData dma_data;
    Sint32 unk40;
} DTX_OBJ;
typedef DTX_OBJ* DTX;
typedef struct {
    Sint8 unk0;
    Sint8 stat;
    Sint8 read_flg;
    Sint8 unk3;
    SJ sj;
    void* cvfs;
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
    void (*eos_callback)(void*);
    void* eos_callback_context;
    Sint32 unk40;
    Sint8 pause;
    Sint8 unk45;
    Sint8 unk46;
    Sint8 unk47;
    Sint8 unk48;
    Sint8 unk49;
    char pad4A[6];
    const Char8* fname;
    void* dir;
    Sint32 cur_ofst;
    Uint32 unk5C;
} ADXSTM_OBJ;
typedef ADXSTM_OBJ* ADXSTM;
typedef struct {
    Sint32 id;
    const Char8* fname;
    Sint32 unk8;
    void* dir;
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
typedef LSC_OBJ* LSC;
typedef void* SRD;
typedef struct {
               void (*ExecServer)();
               void (*EntryErrFunc)();
               Sint32 (*GetFileSize)();
               void (*unkC)();
               void* (*Open)(Char8* device_name, void*, Sint32);
               void (*Close)(void* fd);
               Sint32 (*Seek)(void* fd, Sint32 offset, Sint32 whence);
               Sint32 (*Tell)(void* fd);
               Sint32 (*ReqRd)(void* fd, Sint32 len, void* buf);
               void (*unk24)();
               void (*StopTr)();
               Sint32 (*GetStat)(void* fd);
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
typedef struct {
    CVFSDevice* device;
    void* fd;
} CVFSHandle;
typedef struct {
               Sint8 used;
               Sint8 unk1;
               Sint8 stat;
               Sint8 unk3;
               Sint32 unk4;
               Sint32 unk8;
               Sint32 unkC;
               Sint32 unk10;
               Sint32 unk14;
               void* unk18;
               SRD srd;
               sceCdlFILE unk20;
               sceCdRMode cdrmode;
} DVG_CI_OBJ;
typedef DVG_CI_OBJ* DVG_CI;
typedef struct {
    Uint32 lsn;
    Uint32 size;
} DVG_FLIST_SUB;
typedef struct {
    uintptr_t unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;
void ADXB_SetAc3InSj(ADXB adxb, SJ sj);
void ADXB_SetAhxInSj(ADXB adxb, SJ sj);
Sint32 ADXB_CheckAc3(void*);
Sint32 ADXB_DecodeHeaderAc3(ADXB, void*, Sint32);
void ADXB_ExecOneAc3(ADXB adxb);
void ADXB_ExecOneAhx(ADXB adxb);
void ADXB_SetAc3DecSmpl(ADXB adxb, Sint32 samples);
void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 samples);
void ADXB_Ac3TermSupply(ADXB adxb);
void ADXB_AhxTermSupply(ADXB adxb);
void ADXB_Init();
ADXB ADXB_Create(Sint32 arg0, void* arg1, Sint32 arg2, Sint32 arg3);
void ADXB_Destroy(ADXB);
void ADXB_Stop(ADXB);
Sint32 ADXB_GetSfreq(ADXB adxb);
Sint32 ADXB_GetNumChan(ADXB adxb);
Sint32 ADXB_GetOutBps(ADXB adxb);
Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);
Sint32 ADXB_GetNumLoop(ADXB adxb);
Sint32 ADXB_GetAinfLen(ADXB adxb);
Sint16 ADXB_GetDefOutVol(ADXB adxb);
void* ADXB_GetPcmBuf(ADXB adxb);
void ADXB_EntryGetWrFunc(ADXB adxb, void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*), void* object);
Sint32 ADXB_GetFormat(ADXB adxb);
Sint32 ADXB_DecodeHeader(ADXB adxb, void* header, Sint32 len);
Sint32 ADXB_GetBlkSmpl(ADXB adxb);
Sint16 ADXB_GetDefPan(ADXB adxb, Sint32 arg1);
Sint32 ADXB_GetStat(ADXB adxb);
void ADXB_ExecHndl(ADXB adxb);
void ADXB_EntryData(ADXB adxb, Sint32 arg1, Sint32 arg2);
void ADXB_Start(ADXB adxb);
Sint32 ADXB_GetDecDtLen(ADXB adxb);
Sint32 ADXB_GetDecNumSmpl(ADXB adxb);
void ADXB_Reset(ADXB adxb);

extern void (*ac3setsjifunc)(Sint32, SJ);
extern void (*ac3termsupplyfunc)(Sint32);
extern void (*ac3execfunc)();
extern Sint32 padding;
extern void (*ahxsetsjifunc)(Sint32, SJ);
extern void (*ahxsetdecsmplfunc)(Sint32, Sint32);
extern void (*ahxtermsupplyfunc)(Sint32);
extern void (*ahxexecfunc)();

void ADXB_SetAc3InSj(ADXB adxb, SJ sj);

void ADXB_SetAc3DecSmpl(ADXB adxb, Sint32 samples);

void ADXB_Ac3TermSupply(ADXB adxb);

void ADXB_ExecOneAc3(ADXB adxb);

// src: DECOMPME vJ0yf.c ADXB_DecodeHeaderAc3
Sint32 ADXB_DecodeHeaderAc3(ADXB adxb, void* arg1, Sint32 arg2) {
    if (adxb->unkBC == 0) {
        return 0;
    }
    
    adxb->unk88 = 0;
    adxb->unk2 = 1;
    adxb->channel_count = 1;
    adxb->sample_bitdepth = 0x10;
    adxb->total_samples = 0x7FFFFFFF;
    adxb->block_size = 0x7F;
    adxb->samples_per_block = 0x600;
    adxb->format = 0xF;
    adxb->unk48.unk8 = 1;
    adxb->unk48.unkC  = 0x7F;
    adxb->unk48.unk10 = 0x600;
    adxb->unk48.unk14 = adxb->unk3C;
    adxb->unk48.unk18 = adxb->unk40;
    adxb->unk48.unk1C = adxb->unk44;
    adxb->unk8C = 0;
    adxb->unk1C = 0;
    adxb->unk24 = 0;
    adxb->unk26 = 0;
    adxb->unk20 = 0;
    adxb->unk28 = 0;
    adxb->unk2C = 0;
    adxb->unk30 = 0;
    adxb->unk34 = 0;
    adxb->sample_rate = 48000;
    return 1;
}

Sint32 ADXB_CheckAc3(void* buf);

void ADXB_SetAhxInSj(ADXB adxb, SJ sj);

void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 samples);

void ADXB_ExecOneAhx(ADXB adxb);

void ADXB_AhxTermSupply(ADXB adxb);
