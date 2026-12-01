// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/ngNls): ngNls.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define SIF_INIT (1 << 0)
#define SJ_INNER_NUM(bgn,end) ((end) - (bgn) + 1)
#define ADXF_PTINFO_DEFINED 
#define ADXF_CMD_OPEN_AFS (2)
#define ADXF_ADD_DEFINED 
#define TARGET_PS2 1
#define TRUE (1)
#define ADXF_CMD_SEEK (6)
#define ADXF_CALC_DIRREC_SIZ(n_dirent) (sizeof(ADXF_ROFS_DIRREC) - sizeof(ADXF_ROFS_DIRRECENT) + (n_dirent) * sizeof(ADXF_ROFS_DIRRECENT))
#define ADXF_DEF_ALIGN_CALC (0xFFFFFFC0)
#define SJ_OFF_LSB1(val) ((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val) ((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val) (((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB5(val) (((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val) (((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val) (((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val) ((((Uint32)(val)) >> (8)) << (8))
#define SIF_TO_EE 0x1
#define ADXF_ROFS_VOLNAME_SIZ (ADXF_ROFS_VOLNAME_LEN + 1)
#define SIF_TO_IO 0x1
#define ADXF_CALC_LIBWORK_SIZ(max_open,max_volume,max_dirent) (sizeof(ADXF_ROFS_WK) + ((max_open) + 1) * sizeof(ADXF_ROFS_OBJ) + (ADXF_CALC_DIRREC_SIZ(max_dirent) + sizeof(ADXF_ROFS_VOL)) * ((max_volume) + 1))
#define ADXF_DEF_SCT_SIZE (2048)
#define SIF_DMA_SPR 0x8
#define SJ_OFF_LSB(val,n) ((((Uint32)(val)) >> (n)) << (n))
#define ADXF_ERR_AFS_FILE (-4)
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define SIF_CMD_FLG (1 << 17)
#define _TYPEDEF_Sint32 
#define SIF_DBG_2 (1 << 3)
#define SIF_DBG_3 (1 << 4)
#define ADXF_ROFS_VOLNAME_LEN (8)
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define CRI_XPT_H 
#define SJ_LIN_DATA (1)
#define LSC_MAX_OBJ 16
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define ADX_FINI_H 
#define ADXF_ERR_INTERNAL (-2)
#define _TYPEDEF_Float16 
#define ADXF_CALC_PTINFO_SIZE(n) ((ADXF_CALC_PTINFO_REAL_SIZE(n) + sizeof(Sint16)) / 4 * 4)
#define SIF_MSFLG 0x3
#define SJ_FORE_BND2(ptr) SJ_BACK_BND2( ((Uint32)(ptr)) + 1)
#define SJ_FORE_BND4(ptr) SJ_BACK_BND4( ((Uint32)(ptr)) + 3)
#define SJ_FORE_BND8(ptr) SJ_BACK_BND8( ((Uint32)(ptr)) + 7)
#define XPT_TGT_EE 
#define ADXF_CMD_STOP (5)
#define _TYPEDEF_Float64 
#define _TYPEDEF_Sint64 
#define SJ_DEFINED 
#define __STDC_HOSTED__ 0
#define SJCK_LEN_MAX (0x7fffffff)
#define SJUNI_MODE_JOIN (1)
#define SJ_OFF_LSB16(val) ((((Uint32)(val)) >> (16)) << (16))
#define _TYPEDEF_Fixed32 
#define _TYPEDEF_Uint16 
#define ADXF_SEEK_END (2)
#define _TYPEDEF_Uint32 
#define LIBADXE_STRUCTS_H 
#define LSC_MAX_STM 16
#define _TYPEDEF_Uint64 
#define SJCK_DEFINED 
#define ADXF_ROFS_DIRNAME_LEN (31)
#define ADXF_ERR_FATAL (-1)
#define ADXSJD_DEFINED 
#define ADXF_CMD_HSTRY_MAX (16)
#define ADX_FCCH_H 
#define ADXF_PART_MAX (256)
#define ADXF_SPRM_ROFS_DEFINED 
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define M2CTX 1
#define S32_MAX 0x7FFFFFFF
#define _TYPEDEF_Uint8 
#define SJ_LIN_FREE (0)
#define SJ_UngetChunk(sj,id,ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define ADXF_CALC_ADD_PTINFO_SIZE(n) (ADXF_PTIF_CMN_SZ + ((n) * (2 * sizeof(Sint16) + sizeof(Sint32))))
#define S32_INCREMENT_WRAPAROUND(val) (((val) != S32_MAX) ? ((val) + 1) : 0)
#define ADXF_VER "6.33"
#define SJ_VOID_PTR(adr) ((void *)(adr))
#define SIF_FROM_IOP 0x0
#define ADXF_CMD_HSTRY_DEFINED 
#define _SIF_H_DEFS 
#define SJ_ADR_BND32(adr) SJ_FORE_BND32(adr)
#define ADXF_DEF_REQ_RD_SCT (512)
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define SJ_ERR_FATAL (-1)
#define ADXF_CALC_PTINFO_REAL_SIZE(n) (ADXF_PTIF_CMN_SZ + (((n) + 1) * sizeof(Sint16)))
#define SJ_BACK_BND16(ptr) SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define REINTERPRET_AS_U32(_num) (*(u32 *)&(_num))
#define SJ_BACK_BND32(ptr) SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define ADX_CRS_H 
#define SIF_MSCOM 0x1
#define SIF_INIT2 (1 << 1)
#define SJ_GetUuid(sj) (*(sj)->vtbl->GetUuid)(sj)
#define ADXF_DEFINED 
#define SJ_ERR_PRM (-3)
#define ADXF_SEEK_CUR (1)
#define ADX_ERRS_H 
#define ADXF_CMD_STOP_NW (7)
#define SIF_DMA_ERT 0x40
#define _TYPEDEF_Sint8 
#define SJ_EntryErrFunc(sj,f,o) (*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define SIF_TO_IOP 0x1
#define SIF_SMFLG 0x4
#define ADXF_RPFS_DIRNAME_SIZ (ADXF_ROFS_DIRNAME_LEN + 1)
#define ADXF_ERR_PRM (-3)
#define ADX_STMC_H 
#define XPT_CCS_LEND 
#define uuid_t UUID
#define SIF_DMA_TAG 0x20
#define ADXF_FNAME_MAX (256)
#define SIF_DMA_INT 0x2
#define __mips64 1
#define ADXF_CMD_OPEN (1)
#define SPR 0x70000000
#define SIF_FROM_EE 0x0
#define ADXF_STAT_ERROR (4)
#define _SJ_H_INCLUDED 
#define ADXF_STAT_STOP (1)
#define NULL 0
#define ADXSTM_DEFINED 
#define SIF_FROM_IO 0x0
#define ADXF_FILE_MAX (65536)
#define ADXF_STAT_READEND (3)
#define SJ_IsGetChunk(sj,id,nbyte,rbyte) (*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define SJ_FORE_BND16(ptr) SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_FORE_BND32(ptr) SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define SIF_DMA_INT_I 0x2
#define SIF_DMA_INT_O 0x4
#define ADXF_CMD_NUM_MAX (16)
#define __EE__ 
#define SJ_OFF_LSB4(val) (((Uint32)(val)) & (0xfffffff0))
#define FALSE (0)
#define SIF_DMA_BSN 0x10
#define SJ_GetNumData(sj,id) (*(sj)->vtbl->GetNumData)(sj, id)
#define ADXF_CMD_CLOSE (3)
#define SJUNI_MODE_SEPA (0)
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define ADXF_STAT_READING (2)
#define SJUNI_CALC_WORK(nck) ((nck)*16)
#define SIF_SMCOM 0x2
#define TYPES_H 
#define ADXF_ROFS_FNAME_SIZ (ADXF_ROFS_FNAME_LEN + 1)
#define _TYPEDEF_Char8 
#define ADXF_CMD_READ_NW32 (4)
#define ATTR_ALIGNED(value) 
#define ADXRNA_DEFINED 
#define ADXF_ERR_FSIZE (-5)
#define NG (-1)
#define OK (0)
#define ON (1)
#define UUID_DEFINED 
#define ADXF_SEEK_SET (0)
#define ADXF_ROFS_FNAME_LEN (31)
#define SJ_PutChunk(sj,id,ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define ADXF_DEF_DMA_ALIGN (64)
#define SJ_IS_INNER(x,bgn,end) ( ((x) >= (bgn)) && ((x) <= (end)) )
#define ADXF_CALC_TMPBUF_SIZE(n) ((((n + 1) * 8) + (ADXF_DEF_SCT_SIZE - 1)) / ADXF_DEF_SCT_SIZE * ADXF_DEF_SCT_SIZE)
#define ADXF_OBJ_MAX (16)
#define _MEMORY_H 
#define ADXF_ERR_OK (0)
#define _LANGUAGE_C 1
#define _CRI_ADXF_H_INCLUDED 
#define SJ_GET_ENDPOS(bgn,num) ((bgn) + (num) - 1)
#define SJ_VER "6.10"
#define ADXF_PTIF_CMN_SZ ((6 * sizeof(Sint32)) + (ADXF_FNAME_MAX * sizeof(Sint8)))
#define SJ_ERR_INTERNAL (-2)
#define _MIPS_SZLONG 32
#define _TYPEDEF_Bool 
#define INCLUDE_ASM(FOLDER,NAME) 
#define SIF_DBG_1 (1 << 2)
#define SJ_SIZ_BND32(siz) ((siz) + 32)
#define ADX_FS_H 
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
void ADXCRS_Init();
void ADXCRS_Lock();
void ADXCRS_Unlock();
void ADXERR_Init();
void ADXERR_Finish();
void ADXERR_CallErrFunc1(s8 *);
void ADXERR_CallErrFunc2(s8 *, s8 *);
void ADXERR_ItoA2(s32, s32, s8 *, s32);
void ADXF_Ocbi(Sint8 *buf, Sint32 bsize);
typedef struct _adx_fs {
    Sint8 used;
    Sint8 stat;
    Sint8 sjflag;
    Sint8 stopnw_flg;
    ADXSTM stm;
    SJ sj;
    Sint32 fnsct;
    Sint32 fsize;
    Sint32 skpos;
    Sint32 rdstpos;
    Sint32 rqsct;
    Sint32 rdsct;
    Sint8 *buf;
    Sint32 bsize;
    Sint32 rqrdsct;
    Sint32 ofst;
    void *dir;
    const Char8 *unk38;
    Sint32 unk3C;
    Sint32 unk40;
} ADX_FS;
typedef ADX_FS *ADXF;
typedef struct _adxf_ptinfo {
    struct _adxf_ptinfo *next;
    Sint32 size;
    Sint32 nfile;
    Uint16 nentry;
    Sint8 type;
    Sint8 rev;
    Sint8 fname[(256)];
    void *curdir;
    Sint32 ofst;
    Sint32 top;
} ADXF_PTINFO;
typedef struct _adxf_add_info {
    Uint16 flid;
    Uint16 fnsct;
    Sint32 ofst;
} ADXF_ADD_INFO;
typedef struct _adxf_cmd_hstry {
    Uint8 cmdid;
    Uint8 fg;
    Uint16 ncall;
    Sint32 prm[3];
} ADXF_CMD_HSTRY;
void ADXF_Init(void);
void ADXF_Finish(void);
Sint32 ADXF_LoadPartitionNw(Sint32 ptid, Char8 *fname, void *dir, void *ptinfo);
Sint32 ADXF_LoadPartitionFromAfsNw(Sint32 set_ptid, Sint32 rd_ptid, Sint32 rd_flid, void *ptinfo);
Sint32 ADXF_LoadPtNwEx(Sint32 ptid, Char8 *fname, void *dir, void *ptinfo, void *tmpbuf, Sint32 tbsize);
Sint32 ADXF_LoadPtFromAfsNwEx(Sint32 set_ptid, Sint32 rd_ptid, Sint32 rd_flid, void *ptinfo, void *tmpbuf,
                              Sint32 tbsize);
Sint32 ADXF_GetPtStat(Sint32 ptid);
Sint32 ADXF_GetPtStatEx(Sint32 ptid);
void ADXF_StopPtLd(void);
Sint32 ADXF_GetPtinfoSize(Sint32 ptid);
ADXF ADXF_Open(Char8 *fname, void *atr);
ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid);
void ADXF_Close(ADXF adxf);
void ADXF_CloseAll(void);
Sint32 ADXF_ReadSj(ADXF adxf, Sint32 nsct, SJ sj);
Sint32 ADXF_ReadNw(ADXF adxf, Sint32 nsct, void *buf);
Sint32 ADXF_Stop(ADXF adxf);
Sint32 ADXF_StopNw(ADXF adxf);
void ADXF_ExecServer(void);
Sint32 ADXF_Seek(ADXF adxf, Sint32 pos, Sint32 type);
Sint32 ADXF_Tell(ADXF adxf);
Sint32 ADXF_GetFsizeSct(ADXF adxf);
Sint32 ADXF_GetFsizeByte(ADXF adxf);
Sint32 ADXF_GetNumReqSct(ADXF adxf, Sint32 *seekpos);
Sint32 ADXF_GetNumReadSct(ADXF adxf);
Sint32 ADXF_GetStat(ADXF adxf);
Sint32 ADXF_GetFnameRange(Sint32 ptid, Sint32 flid, Char8 *fname, Sint32 *ofst, Sint32 *fnsct);
Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8 *fname, void **dir, Sint32 *ofst, Sint32 *fnsct);
void ADXF_SetReqRdSct(ADXF adxf, Sint32 nsct);
Sint32 ADXF_GetStatRead(ADXF adxf);
typedef struct ADXF_ROFS_STWK ADXF_ROFS_WK;
typedef struct ADXF_ROFS_PFSIFTBL ADXF_ROFS_PFSTBL;
typedef struct ADXF_ROFS_DEVIFTBLE ADXF_ROFS_DEVTBL;
typedef struct ADXF_ROFS_LIBIFTBLE ADXF_ROFS_LIFTBL;
typedef struct {
    Sint32 fad;
    Sint32 fsize;
    Uint8 flag;
    Uint8 sid;
    Char8 fname[((31) + 1)];
    Uint8 pad[6];
} ADXF_ROFS_DIRRECENT;
typedef struct {
    Sint32 dir_num;
    Sint32 max_ent;
    Sint32 dir_fad;
    Char8 volname[((31) + 1)];
    Sint32 pad;
    ADXF_ROFS_DIRRECENT dirrec_tbl[1];
} ADXF_ROFS_DIRREC;
typedef ADXF_ROFS_DIRREC *ADXF_ROFS_DIRRECBUF;
typedef struct {
    Char8 volname[((8) + 1)];
    void *img_hn;
    Sint32 zisb;
    Sint32 ptbl_cba;
    Sint32 ptbl_size;
    ADXF_ROFS_DIRRECBUF curdir;
} ADXF_ROFS_VOL;
typedef struct {
    ADXF_ROFS_WK *wk;
    Sint32 fid;
    Sint32 fad;
    Sint32 ofs;
    Sint32 fsize;
    Sint32 fsctsize;
    ADXF_ROFS_VOL *vol;
    Sint32 rsize;
    Sint32 trns_seg;
    Sint32 trns_ofs;
    Sint32 trns_unit;
    Uint8 *rdadr;
    Sint16 used;
    Sint16 act;
    Sint16 stat;
    Sint16 err;
} ADXF_ROFS_OBJ;
typedef ADXF_ROFS_OBJ *ADXF_ROFS;
extern struct ADXF_ROFS_STWK {
    Bool f_init;
    Sint32 max_open;
    Sint32 max_volume;
    Sint32 max_dirent;
    Uint32 exec_server_cnt;
    ADXF_ROFS syshdl;
    ADXF_ROFS hndtbl;
    ADXF_ROFS_VOL *vollist;
    ADXF_ROFS_VOL *curvol;
    ADXF_ROFS_DIRRECBUF dirbuf;
    ADXF_ROFS_PFSTBL *pfs;
    ADXF_ROFS_DEVTBL *dev;
    ADXF_ROFS_LIFTBL *liftbl;
    void (*g_errcb)(void *, Char8 *, Sint32);
    void *g_errcb_1st;
    Uint32 sctbuf[((2048) * 2 + 64) / 4];
    ADXF_ROFS_OBJ hndlist[1];
};
typedef struct {
    Sint32 max_open;
    Sint32 max_volume;
    Sint32 max_dirent;
    void *rofs_work;
} ADXF_SPRM_ROFS;
void ADXF_SetupRofs(void *sprmr);
void ADXF_ShutdownRofs(void);
Sint32 ADXF_AddRofsVol(Char8 *volname, Char8 *imgname);
void ADXF_DelRofsVol(Char8 *volname);
Bool ADXF_IsRofsVol(Char8 *volname);
void ADXF_SetDefDev(Char8 *volname);
extern ADX_FS adxf_obj[(16)];
extern ADXF_PTINFO *adxf_ptinfo[(256)];
extern Sint32 adxf_ocbi_fg;
extern ADXF_CMD_HSTRY adxf_cmd_hstry[(16)];
extern Sint16 adxf_cmd_ncall[(16)];
extern Sint32 adxf_hstry_no;
extern ADXF adxf_ldptnw_hn;
extern Sint32 adxf_ldptnw_ptid;
void adxf_SetCmdHstry(Sint32 ncall, Sint32 fg, Sint32 ptid, Sint32 flid, Sint32 type);
ADXF adxf_CreateAdxFs();
Sint32 adxf_SetAfsFileInfo(ADXF adxf, Sint32 ptid, Sint32 flid);
void ADXF_Close(ADXF adxf);
Char8 *ADXF_GetFnameFromPt(Sint32);
Sint32 ADXSTM_Init();
void ADXSTM_Finish();
ADXSTM ADXSTM_Create(SJ, Sint32);
Sint32 ADXSTM_GetFileSct(ADXSTM stm);
void ADXSTM_OpenCvfs(ADXSTM stm);
Sint32 ADXSTM_GetStat(ADXSTM stm);
void ADXSTM_BindFile(ADXSTM stm, const Char8 *fname, void *dir, Sint32 arg3, Sint32 arg4);
void ADXSTM_ReleaseFile(ADXSTM stm);
void ADXSTM_SetSj(ADXSTM stm, SJ sj);
Sint32 ADXSTM_Start(ADXSTM stm);
void ADXSTM_Stop(ADXSTM stm);
void ADXSTM_Destroy(ADXSTM stm);
void ADXSTM_ExecServer();
void ADXSTM_SetEos(ADXSTM stm, Sint32 eos);
Sint32 ADXSTM_SetReqRdSize(ADXSTM stm, Sint32 size);
void ADXSTM_SetPause(ADXSTM stm, Sint8 sw);
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 offset);
Sint32 ADXSTM_Start2(ADXSTM stm, Sint32 arg1);
Sint32 ADXSTM_Tell(ADXSTM stm);
void ADXSTM_EntryEosFunc(ADXSTM stm, void (*func)(void *), void *context);
void ADXSTM_ReleaseFileNw(ADXSTM stm);
extern void *memchr(const void *p, int c, size_t n);
extern int memcmp(const void *s1, const void *s2, size_t n);
extern void *memcpy(void *dest, const void *src, size_t n);
extern void *memmove(void *dest, const void *src, size_t n);
extern void *memset(void *s, int c, size_t n);
Sint32 adxf_ChkPrmPt(Uint32 ptid, void *ptinfo);
Sint32 adxf_LoadPtBothNw(Sint32 ptid, Sint32 arg1, Sint32 arg2, Char8 *fname, void *dir, void *ptinfo, void *tmpbuf,
                         Sint32 tbsize, Sint32 arg8);
extern Sint32 adxf_flno;
extern void* adxf_ldpt_buf;
extern Sint32 adxf_ldpt_rdsct;

extern char D_0021B950[];
extern char D_0021B980[];
extern char D_0021B9D8[];
extern char D_0021B9A8[];
// src: DECOMPME ngNls.c adxf_LoadPtBothNw
Sint32 adxf_LoadPtBothNw(Sint32 ptid, Sint32 arg1, Sint32 arg2, Char8* fname, void* dir, void* ptinfo, void* tmpbuf, Sint32 tbsize, Sint32 rev) {
    Sint32 ofst;
    Sint32 fnsct;
    ADXF_PTINFO* _ptinfo = ptinfo;
    Sint32 err;

    if (tmpbuf == NULL) {
        ADXERR_CallErrFunc1(D_0021B950 /* "E1110701:'tmpbuf' is null.(load partition)" */);
        return ADXF_ERR_PRM;
    }

    if (tbsize <= 0) {
        ADXERR_CallErrFunc1(D_0021B980 /* "E1110702:'tbsize' <= 0.(load partition)" */);
        return ADXF_ERR_PRM;
    }

    err = adxf_ChkPrmPt(ptid, _ptinfo);

    if (err < 0) {
        return err;
    }
    
    if (adxf_ldptnw_ptid >= 0) {
        ADXERR_CallErrFunc1(D_0021B9A8 /* "E0042401:multi-load partition.(load partition)" */);
        return ADXF_ERR_FATAL;
    }

    adxf_ldptnw_ptid = ptid;
    adxf_flno = 0;
    memset(_ptinfo, 0, sizeof(ADXF_PTINFO));
    adxf_ptinfo[ptid] = _ptinfo;
    _ptinfo->next = NULL;

    if (fname == NULL) {
        adxf_ldptnw_hn = ADXF_OpenAfs(arg1, arg2);

        if (adxf_ldptnw_hn == NULL) {
            ADXERR_CallErrFunc1(D_0021B9D8 /* "E9040804:can't open file.(load partition)" */);
            return ADXF_ERR_FATAL;
        }
        
        err = ADXF_GetFnameRangeEx(arg1, arg2, _ptinfo->fname, &dir, &ofst, &fnsct);

        if (err < 0) {
            return err;
        }
        
        _ptinfo->ofst = ofst;
    } else {
        adxf_ldptnw_hn = ADXF_Open(fname, dir);

        if (adxf_ldptnw_hn == NULL) {
            ADXERR_CallErrFunc1(D_0021B9D8 /* "E9040804:can't open file.(load partition)" */);
            return ADXF_ERR_FATAL;
        }
    
        strncpy(_ptinfo->fname, fname, ADXF_FNAME_MAX);
    }

    _ptinfo->type = 0;
    _ptinfo->rev = rev;
    _ptinfo->curdir = dir;
    adxf_ldpt_buf = tmpbuf;
    adxf_ldpt_rdsct = tbsize / 2048;
    err = ADXF_ReadNw(adxf_ldptnw_hn, adxf_ldpt_rdsct, adxf_ldpt_buf);

    if (err < 0) {
        ADXF_Close(adxf_ldptnw_hn);
        return err;
    }
    
    _ptinfo->nfile = 0;
    return ADXF_ERR_OK;
}
