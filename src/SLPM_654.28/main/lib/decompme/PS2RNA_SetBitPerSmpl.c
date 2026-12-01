// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/sK107): sK107.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define SCE_STM_RUGO (SCE_STM_RUSR | SCE_STM_RGRP | SCE_STM_ROTH)
#define SCE_STM_FLNK (0x4 << 12)
#define SIF_INIT (1 << 0)
#define SJ_INNER_NUM(bgn,end) ((end) - (bgn) + 1)
#define DTX_H 
#define SJR_CLT_H 
#define SCE_EBINDMISS 0x10000
#define SCE_WRONLY 0x0002
#define SCE_STDIO_EVERSION SCE_STDIO_ERROR_ENCODE(SCE_EVERSION)
#define TARGET_PS2 1
#define HDIOC_SMARTSTAT (('H' << 8) | 9)
#define SCE_STDIO_ENXIO SCE_STDIO_ERROR_ENCODE(SCE_ENXIO)
#define TRUE (1)
#define PS2RNA_WORK_SIZE 0x8D0
#define SCE_STDIO_ERROR_ENCODE(err) SCE_ERROR_ENCODE(SCE_ERROR_PREFIX_STDIO, (err) & 0xffff)
#define FDIOC_BLKIO (('F' << 8) | 1)
#define SJ_OFF_LSB1(val) ((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val) ((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val) (((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB5(val) (((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val) (((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val) (((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val) ((((Uint32)(val)) >> (8)) << (8))
#define SCE_STM_RUSR 00400
#define va_start(__AP,__LASTARG) (__AP = ((char*) __builtin_next_arg (__LASTARG) - (__builtin_args_info (2) >= 8 ? 0 : (8 - __builtin_args_info (2)) * __va_reg_size)))
#define SIF_TO_EE 0x1
#define SCE_STM_FMT (0xf << 12)
#define SCE_EMFILE 24
#define SCE_STM_FDIR (0x1 << 12)
#define SIF_TO_IO 0x1
#define PIOCATTRDEL (('p' << 8) | 4)
#define CDIOC_DISKRDY (('C' << 8) | 37)
#define IOP_IMAGE_FILE "IOPRP300.IMG"
#define SCE_SIF_TYPECHAR 0
#define SCE_SIF_TYPESHORT 1
#define CIOCSTREAMPAUSE (('c' << 8) | 13)
#define PDIOC_CLRFSCKSTAT (('P' << 8) | 5)
#define SIF_DMA_SPR 0x8
#define SJ_OFF_LSB(val,n) ((((Uint32)(val)) >> (n)) << (n))
#define CDIOC_TRAYREQ (('C' << 8) | 33)
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define SIF_CMD_FLG (1 << 17)
#define _TYPEDEF_Sint32 
#define SIF_DBG_2 (1 << 3)
#define SIF_DBG_3 (1 << 4)
#define SCE_SEEK_CUR (1)
#define HDIOC_STATUS (('H' << 8) | 7)
#define SCE_MT_RDONLY 0x01
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define CRI_XPT_H 
#define SJ_LIN_DATA (1)
#define SCE_ECALLMISS 0x10001
#define LSC_MAX_OBJ 16
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define SCE_STM_XUGO (SCE_STM_XUSR | SCE_STM_XGRP | SCE_STM_XOTH)
#define HIOCNSUB (('h' << 8) | 3)
#define SCE_STM_WUGO (SCE_STM_WUSR | SCE_STM_WGRP | SCE_STM_WOTH)
#define _TYPEDEF_Float16 
#define SIF_MSFLG 0x3
#define PS2PSJ_MAX_OBJ 32
#define SJ_FORE_BND2(ptr) SJ_BACK_BND2( ((Uint32)(ptr)) + 1)
#define SJ_FORE_BND4(ptr) SJ_BACK_BND4( ((Uint32)(ptr)) + 3)
#define SJ_FORE_BND8(ptr) SJ_BACK_BND8( ((Uint32)(ptr)) + 7)
#define SCE_CST_SIZE 0x0004
#define XPT_TGT_EE 
#define CDIOC_GETTOC (('C' << 8) | 135)
#define _TYPEDEF_Float64 
#define SCE_STDIO_EISDIR SCE_STDIO_ERROR_ENCODE(SCE_EISDIR)
#define SCE_STDIO_ENOENT SCE_STDIO_ERROR_ENCODE(SCE_ENOENT)
#define SCE_STM_XUSR 00100
#define SCE_STM_WOTH 00002
#define _TYPEDEF_Sint64 
#define CIOCSTREAMRESUME (('c' << 8) | 14)
#define SJ_DEFINED 
#define __STDC_HOSTED__ 0
#define SCE_NOBUF 0x4000
#define SJCK_LEN_MAX (0x7fffffff)
#define HDIOC_FORMATVER (('H' << 8) | 8)
#define SCE_FSTYPE_PFS 0x0100
#define _eekernel_h_ 
#define SCE_ETYPEMISS 0x10002
#define PIOCATTRADD (('p' << 8) | 3)
#define SJUNI_MODE_JOIN (1)
#define SCE_STDIO_ENODEV SCE_STDIO_ERROR_ENCODE(SCE_ENODEV)
#define SJ_OFF_LSB16(val) ((((Uint32)(val)) >> (16)) << (16))
#define SCE_EXCL 0x0800
#define CDIOC_POWEROFF (('C' << 8) | 35)
#define CDIOC_STREAMINIT (('C' << 8) | 39)
#define SCE_STDIO_EINVAL SCE_STDIO_ERROR_ENCODE(SCE_EINVAL)
#define _TYPEDEF_Fixed32 
#define PDIOC_ZONESZ (('P' << 8) | 1)
#define CDIOC_SPINSTM (('C' << 8) | 129)
#define CDIOC_FSCACHEINIT (('C' << 8) | 149)
#define _TYPEDEF_Uint16 
#define DDIOC_OFF (('D' << 8) | 2)
#define _TYPEDEF_Uint32 
#define LIBADXE_STRUCTS_H 
#define SCE_STDIO_EDEVICE_BROKEN SCE_STDIO_ERROR_ENCODE(SCE_EDEVICE_BROKEN)
#define LSC_MAX_STM 16
#define _TYPEDEF_Uint64 
#define ExitHandler() asm("sync.l; ei")
#define SJCK_DEFINED 
#define SCE_STM_ISLNK(m) (((m) & SCE_STM_FMT) == SCE_STM_FLNK)
#define CIOCSTREAMSTAT (('c' << 8) | 15)
#define SCE_PAD_ADDRESS 0x1
#define SJX_H 
#define CDIOC_BREAK (('C' << 8) | 40)
#define ADXSJD_DEFINED 
#define SCE_STM_XGRP 00010
#define SCE_STM_RGRP 00040
#define SCE_STM_ALLUGO (SCE_STM_SUID | SCE_STM_SGID | SCE_STM_SVTX | SCE_STM_RWXUGO)
#define SCE_STM_SUID 04000
#define DTR_H 
#define CDIOC_INIT (('C' << 8) | 138)
#define RESIDENT_END (0)
#define SCE_MT_ROBUST 0x02
#define IOP_IMAGE_file "ioprp300.img"
#define SCE_CST_AT 0x0010
#define SCE_ENODEV 19
#define SCE_STDIO_ENOSPC SCE_STDIO_ERROR_ENCODE(SCE_ENOSPC)
#define SCE_STM_ROTH 00004
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define M2CTX 1
#define SCE_STDIO_EBADF SCE_STDIO_ERROR_ENCODE(SCE_EBADF)
#define S32_MAX 0x7FFFFFFF
#define _TYPEDEF_Uint8 
#define SCE_SEEK_SET (0)
#define SJ_LIN_FREE (0)
#define PDIOC_GETFSCKSTAT (('P' << 8) | 4)
#define SJ_UngetChunk(sj,id,ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SCE_STDIO_ENOTDIR SCE_STDIO_ERROR_ENCODE(SCE_ENOTDIR)
#define S32_INCREMENT_WRAPAROUND(val) (((val) != S32_MAX) ? ((val) + 1) : 0)
#define SCE_CST_MT 0x0020
#define NO_RESIDENT_END (1)
#define SJ_VOID_PTR(adr) ((void *)(adr))
#define HDIOC_IDLEIMM (('H' << 8) | 11)
#define SIF_FROM_IOP 0x0
#define PDIOC_CLOSEALL (('P' << 8) | 3)
#define SCE_STM_RWXUGO (SCE_STM_RWXU | SCE_STM_RWXG | SCE_STM_RWXO)
#define CDIOC_STATUS (('C' << 8) | 34)
#define _SIF_H_DEFS 
#define SJ_ADR_BND32(adr) SJ_FORE_BND32(adr)
#define SCE_ENXIO 6
#define SCE_TRUNC 0x0400
#define SCE_RDWR 0x0003
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define SJ_ERR_FATAL (-1)
#define CDIOC_MMODE (('C' << 8) | 36)
#define SCE_MT_ERRCHECK 0x04
#define SJ_BACK_BND16(ptr) SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define REINTERPRET_AS_U32(_num) (*(u32 *)&(_num))
#define SCE_STDIO_EMFILE SCE_STDIO_ERROR_ENCODE(SCE_EMFILE)
#define SJ_BACK_BND32(ptr) SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define CDIOC_GETERROR (('C' << 8) | 32)
#define SIF_MSCOM 0x1
#define REMOVABLE_RESIDENT_END (2)
#define SCE_STM_SGID 02000
#define SIF_INIT2 (1 << 1)
#define SJ_GetUuid(sj) (*(sj)->vtbl->GetUuid)(sj)
#define SJ_ERR_PRM (-3)
#define HDIOC_FLUSH (('H' << 8) | 4)
#define CDIOC_FSCACHEDELETE (('C' << 8) | 151)
#define SCE_CST_CT 0x0008
#define SCE_STM_XOTH 00001
#define SCE_STDIO_EEXIST SCE_STDIO_ERROR_ENCODE(SCE_EEXIST)
#define PIOCATTRLOOKUP (('p' << 8) | 5)
#define __va_copy(dest,src) (dest) = (src)
#define SIF_DMA_ERT 0x40
#define _TYPEDEF_Sint8 
#define _STDARG_H 
#define SJ_EntryErrFunc(sj,f,o) (*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define SIF_TO_IOP 0x1
#define SCE_STDIO_EFBIG SCE_STDIO_ERROR_ENCODE(SCE_EFBIG)
#define SIF_SMFLG 0x4
#define FAREWELL_END (1)
#define XPT_CCS_LEND 
#define uuid_t UUID
#define SIF_DMA_TAG 0x20
#define SCE_RDONLY 0x0001
#define CDIOC_STOP (('C' << 8) | 133)
#define PS2RNA_MAX_OBJ 16
#define SIF_DMA_INT 0x2
#define SCE_STM_RWXG 00070
#define SCE_STM_RWXO 00007
#define SCE_STM_RWXU 00700
#define CDIOC_TRYCNT (('C' << 8) | 130)
#define __mips64 1
#define SCE_SEEK_END (2)
#define SCE_CST_PRVT 0x0040
#define SPR 0x70000000
#define HDIOC_MAXSECTOR (('H' << 8) | 1)
#define PIOCATTRREAD (('p' << 8) | 6)
#define SIF_FROM_EE 0x0
#define SCE_NOWAIT 0x8000
#define _SJ_H_INCLUDED 
#define SCE_STDIO_EACCES SCE_STDIO_ERROR_ENCODE(SCE_EACCES)
#define NULL 0
#define PDIOC_ZONEFREE (('P' << 8) | 2)
#define ADXSTM_DEFINED 
#define SIF_FROM_IO 0x0
#define CDIOC_GETDISKTYP (('C' << 8) | 31)
#define SCE_MT_RDWR 0x00
#define PIOCALLOC (('p' << 8) | 1)
#define SCE_CST_MODE 0x0001
#define SJ_IsGetChunk(sj,id,nbyte,rbyte) (*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define __va_rounded_size(__TYPE) (((sizeof (__TYPE) + 8 - 1) / 8) * 8)
#define SCE_STM_SVTX 01000
#define SJ_FORE_BND16(ptr) SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SCE_STM_C 0x0008
#define SCE_STM_D 0x0020
#define SCE_STM_F 0x0010
#define SCE_STM_R 0x0001
#define SCE_STDIO_EIO SCE_STDIO_ERROR_ENCODE(SCE_EIO)
#define SCE_STM_W 0x0002
#define SCE_STM_X 0x0004
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_FORE_BND32(ptr) SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define SIF_DMA_INT_I 0x2
#define SIF_DMA_INT_O 0x4
#define CDIOC_SEARCHFILE (('C' << 8) | 153)
#define CDIOC_READDVDDUALINFO (('C' << 8) | 137)
#define SCE_STDIO_ENOTEMPTY SCE_STDIO_ERROR_ENCODE(SCE_ENOTEMPTY)
#define SCE_FS_EXECUTING 0x1
#define SCE_NBLOCK 0x0010
#define __MW_STDARG_H__ 
#define SCE_STDIO_ENOMEM SCE_STDIO_ERROR_ENCODE(SCE_ENOMEM)
#define SCE_EINVAL 22
#define _STRING_H 
#define __EE__ 
#define HDIOC_DEV9OFF (('H' << 8) | 6)
#define SJ_OFF_LSB4(val) (((Uint32)(val)) & (0xfffffff0))
#define PIOCFREE (('p' << 8) | 2)
#define __va_next_addr(__AP,__type) ((__AP += __va_reg_size) - __va_reg_size)
#define FALSE (0)
#define SIF_DMA_BSN 0x10
#define SJ_GetNumData(sj,id) (*(sj)->vtbl->GetNumData)(sj, id)
#define _SIFDEV_H_DEFS 
#define SJUNI_MODE_SEPA (0)
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define CDIOC_READCLOCK (('C' << 8) | 12)
#define SCE_SIF_TYPEINT 2
#define SJUNI_CALC_WORK(nck) ((nck)*16)
#define SIF_SMCOM 0x2
#define CDIOC_PAUSE (('C' << 8) | 134)
#define TYPES_H 
#define __va_reg_size 8
#define _TYPEDEF_Char8 
#define SCE_CST_ATTR 0x0002
#define HIOCFLUSH (('h' << 8) | 4)
#define HIOCADDSUB (('h' << 8) | 1)
#define SCE_STM_WUSR 00200
#define SCE_CREAT 0x0200
#define ATTR_ALIGNED(value) 
#define HDIOC_TOTALSECTOR (('H' << 8) | 2)
#define ADXRNA_DEFINED 
#define va_arg(__AP,__type) ((__va_rounded_size (__type) <= __va_reg_size) ? *(__type *) (void *) __va_next_addr (__AP, __type) : (__builtin_classify_type (* (__type *) 0) >= __record_type_class ? **(__type **) (void *) __va_next_addr (__AP, __type) : *(__type *) (void *) __va_next_addr (__AP, __type)))
#define CDIOC_SPINNOM (('C' << 8) | 128)
#define NG (-1)
#define OK (0)
#define ON (1)
#define SCE_ELOADMISS 0x10003
#define UUID_DEFINED 
#define PS2_RNA_H 
#define SCE_STDIO_ELOOP SCE_STDIO_ERROR_ENCODE(SCE_ELOOP)
#define SJ_PutChunk(sj,id,ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SCE_EBADF 9
#define SCE_EVERSIONMISS 0x10004
#define SCE_NOWBDC 0x20000000
#define SJ_IS_INNER(x,bgn,end) ( ((x) >= (bgn)) && ((x) <= (end)) )
#define SCE_FSTYPE_EMPTY 0x0000
#define HIOCDELSUB (('h' << 8) | 2)
#define _LANGUAGE_C 1
#define SJ_GET_ENDPOS(bgn,num) ((bgn) + (num) - 1)
#define va_end(x) ((void)0)
#define SCE_STM_FREG (0x2 << 12)
#define SCE_STM_ISREG(m) (((m) & SCE_STM_FMT) == SCE_STM_FREG)
#define SCE_APPEND 0x0100
#define DDIOC_MODEL (('D' << 8) | 1)
#define SJ_VER "6.10"
#define HDIOC_IDLE (('H' << 8) | 3)
#define HDIOC_FREESECTOR (('H' << 8) | 10)
#define SJ_ERR_INTERNAL (-2)
#define SCE_STDIO_ENAMETOOLONG SCE_STDIO_ERROR_ENCODE(SCE_ENAMETOOLONG)
#define _MIPS_SZLONG 32
#define SCE_STM_ISDIR(m) (((m) & SCE_STM_FMT) == SCE_STM_FDIR)
#define SCE_STDIO_EBUSY SCE_STDIO_ERROR_ENCODE(SCE_EBUSY)
#define HDIOC_SWAPTMP (('H' << 8) | 5)
#define _TYPEDEF_Bool 
#define INCLUDE_ASM(FOLDER,NAME) 
#define SIF_DBG_1 (1 << 2)
#define SCE_STDIO_EROFS SCE_STDIO_ERROR_ENCODE(SCE_EROFS)
#define SJ_SIZ_BND32(siz) ((siz) + 32)
#define CDIOC_STANDBY (('C' << 8) | 132)
#define SJ_BACK_BND2(ptr) SJ_VOID_PTR(SJ_OFF_LSB1(ptr))
#define SJ_BACK_BND4(ptr) SJ_VOID_PTR(SJ_OFF_LSB2(ptr))
#define SJ_BACK_BND8(ptr) SJ_VOID_PTR(SJ_OFF_LSB3(ptr))
#define SCE_STM_WGRP 00020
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
    Sint8 unk0;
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
    Sint8 unk0;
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
    Sint8 unk32;
    Sint8 unk33;
    char pad34[8];
    Sint32 unk3C;
    Sint32 unk40;
    Sint32 unk44[2];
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
DTR DTR_Create(SJ sj, Sint32 arg1);
void DTR_Destroy(DTR dtr);
void DTR_Stop(DTR dtr);
extern Sint32 dtx_send_sw;
void DTX_Init();
DTX DTX_Create(Sint32 id, void *eewk, void *iopwk, Sint32 wklen);
void DTX_Destroy(DTX dtx);
void DTX_SetRcvCbf(DTX dtx, void (*func)(), void *object);
void DTX_SetSndCbf(DTX dtx, void (*func)(), void *object);
Sint32 DTX_CallUrpc(Sint32 arg0, Sint32 *args, Sint32 arg_num, Sint32 *arg3, Sint32 arg4);
void DTX_Finish();
void PS2RNA_Init();
void PS2RNA_Finish();
ADXRNA PS2RNA_Create(SJ *sjo, Sint32 maxnch);
void PS2RNA_Destroy(ADXRNA rna);
void PS2RNA_SetPlaySw(ADXRNA rna, Sint32 sw);
void PS2RNA_SetTransSw(ADXRNA rna, Sint32 sw);
void PS2RNA_SetDiscardSw(ADXRNA rna, Sint32 sw);
Sint32 PS2RNA_GetNumData(ADXRNA rna);
void PS2RNA_SetOutVol(ADXRNA rna, Sint32 vol);
void SJRMT_Init();
Sint32 SJUNI_CreateRmt(Sint32, Sint8 *, Sint32);
void SJRMT_Destroy(Sint32);
void SJRMT_Finish();
void SJX_Init();
Sint32 SJX_Create(SJ, Sint32, Sint32);
void SJX_Destroy(Sint32);
void SJX_Finish();

typedef char* va_list;
extern enum {
  __no_type_class = -1,
  __void_type_class,
  __integer_type_class,
  __char_type_class,
  __enumeral_type_class,
  __boolean_type_class,
  __pointer_type_class,
  __reference_type_class,
  __offset_type_class,
  __real_type_class,
  __complex_type_class,
  __function_type_class,
  __method_type_class,
  __record_type_class,
  __union_type_class,
  __array_type_class,
  __string_type_class,
  __set_type_class,
  __file_type_class,
  __lang_type_class
};
extern struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u_int attr;
    u_int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
void FlushCache(int);
void iFlushCache(int);
void SyncDCache(void *, void *);
void iSyncDCache(void *, void *);
void InvalidDCache(void *, void *);
void iInvalidDCache(void *, void *);
unsigned int GetCop0(int);
unsigned int iGetCop0(int);
int CreateThread(struct ThreadParam *);
int DeleteThread(int);
int StartThread(int, void *arg);
void ExitThread(void);
void ExitDeleteThread(void);
int TerminateThread(int);
int iTerminateThread(int);
int ChangeThreadPriority(int, int);
int iChangeThreadPriority(int, int);
int RotateThreadReadyQueue(int);
int iRotateThreadReadyQueue(int);
int ReleaseWaitThread(int);
int iReleaseWaitThread(int);
int GetThreadId(void);
int ReferThreadStatus(int, struct ThreadParam *);
int iReferThreadStatus(int, struct ThreadParam *);
int SleepThread(void);
int WakeupThread(int);
int iWakeupThread(int);
int CancelWakeupThread(int);
int iCancelWakeupThread(int);
int SuspendThread(int);
int iSuspendThread(int);
int ResumeThread(int);
int iResumeThread(int);
int DelayThread(u_int);
void scePrintf(const char *fmt, ...);
void sceVprintf(const char *fmt, va_list ap);
int sceSnprintf(char *buffer, size_t count, const char *fmt, ...);
int sceVsnprintf(char *buffer, size_t count, const char *fmt, va_list ap);
extern struct sce_stat {
    unsigned int st_mode;
    unsigned int st_attr;
    unsigned int st_size;
    unsigned char st_ctime[8];
    unsigned char st_atime[8];
    unsigned char st_mtime[8];
    unsigned int st_hisize;
    unsigned int st_private[6];
};
extern struct sce_dirent {
    struct sce_stat d_stat;
    char d_name[256];
    void *d_private;
};
typedef enum { sceFsREADING, sceFsWRITING } sceFsRWTYPE;
typedef struct {
    unsigned int lbn;
    unsigned int nblk;
    void *addr;
    unsigned int blksiz;
    sceFsRWTYPE type;
    unsigned int mode;
} sceFsDevctlBlkIO;
extern int sceOpen(const char *filename, int flag, ...);
extern int sceClose(int fd);
extern int sceRead(int fd, void *buf, int nbyte);
extern int sceWrite(int fd, const void *buf, int nbyte);
extern int sceLseek(int fd, int offset, int where);
extern int sceIoctl(int fd, int req, void *);
extern int sceFsReset(void);
extern int sceDopen(const char *dirname);
extern int sceDclose(int fd);
extern int sceDread(int fd, struct sce_dirent *buf);
extern int sceRemove(const char *filename);
extern int sceMkdir(const char *dirname, int flag);
extern int sceRmdir(const char *dirname);
extern int sceGetstat(const char *name, struct sce_stat *buf);
extern int sceChstat(const char *name, struct sce_stat *buf, unsigned int cbit);
extern int sceFormat(const char *path, const char *blkdevname, void *arg, int arglen);
extern int sceChdir(const char *name);
extern int sceSync(const char *path, int flag);
extern int sceMount(const char *fsdevname, const char *blkdevname, int flag, void *arg, int arglen);
extern int sceUmount(const char *name);
extern long sceLseek64(int fd, long offset, int whence);
extern int sceDevctl(const char *devname, int cmd, const void *arg, unsigned int arglen, void *bufp,
                     unsigned int buflen);
extern int sceSymlink(const char *existing, const char *newname);
extern int sceReadlink(const char *path, char *buf, unsigned int bufsize);
extern int sceRename(const char *oldname, const char *newname);
extern int sceIoctl2(int fd, int request, const void *argp, unsigned int arglen, void *bufp, unsigned int buflen);
extern int sceFsInit(void);
extern int *scePowerOffHandler(void (*func)(void *), void *addr);
extern int sceFsSetIopBuf(unsigned int buffsize, unsigned int buffcnt);
extern int sceFsSetIopPrio(int wkthprio);
typedef enum SceStdioFunc { SCE_STDIO_FUNC_ANYTHING = 0 } SceStdioFunc;
int sceStdioConvertError(SceStdioFunc func, int ioerror);
extern int sceSifInitIopHeap(void);
extern void *sceSifAllocIopHeap(unsigned int);
extern int sceSifFreeIopHeap(void *);
extern int sceSifLoadIopHeap(const char *, void *);
extern void *sceSifAllocSysMemory(int, unsigned int, void *);
extern int sceSifFreeSysMemory(void *);
extern unsigned int sceSifQueryMemSize(void);
extern unsigned int sceSifQueryMaxFreeMemSize(void);
extern unsigned int sceSifQueryTotalFreeMemSize(void);
extern void *sceSifQueryBlockTopAddress(void *);
extern unsigned int sceSifQueryBlockSize(void *);
typedef struct {
    unsigned int epc;
    unsigned int gp;
    unsigned int sp;
    unsigned int dummy;
} sceExecData;
extern int sceSifLoadModule(const char *filename, int args, const char *argp);
extern int sceSifLoadModuleBuffer(const void *addr, int args, const char *argp);
extern int sceSifLoadStartModule(const char *filename, int args, const char *argp, int *result);
extern int sceSifLoadStartModuleBuffer(const void *addr, int args, const char *argp, int *result);
extern int sceSifLoadElf(const char *name, sceExecData *data);
extern int sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data);
extern int sceSifStopModule(int modid, int args, const char *argp, int *result);
extern int sceSifUnloadModule(int modid);
extern int sceSifSearchModuleByName(const char *modulename);
extern int sceSifSearchModuleByAddress(const void *addr);
extern int sceSifLoadFileReset(void);
typedef void (*sceSifRebootNotifyHandler)(int mode, void *data);
typedef struct {
    sceSifRebootNotifyHandler func;
    void *data;
    void *gp;
    void *reserve;
} sceSifRebootNotifyData;
extern int sceSifRebootIop(const char *img);
extern int sceSifSyncIop(void);
extern sceSifRebootNotifyData *sceSifSetRebootNotifyBuffer(sceSifRebootNotifyData *p, int size);
extern int sceSifAddRebootNotifyHandler(unsigned int pos, sceSifRebootNotifyHandler pFunc, void *data);
extern int sceSifRemoveRebootNotifyHandler(unsigned int pos);
void *memset(void *s, int c, size_t n);
size_t strlen(const char *s);
char *strcpy(char *dest, const char *src);
char *strcat(char *dest, const char *src);
char *strupr(char *str);
extern Char8 *volatile ps2rna_build;
extern Sint32 ps2rna_max_voice;
extern Sint32 ps2psj_iop_wksize;
extern Sint32 ps2rna_setupvoice_flag;
extern void *ps2psj_iop_work0;
extern void *ps2psj_iop_work;
extern Sint8 ps2psj_alloc_flag;
extern Sint32 ps2rna_psm_wksize;
extern void *ps2rna_psm_wk0;
extern Sint32 ps2rna_psm_wk;
extern Sint32 ps2rna_psm_max_voice;
extern Sint32 ps2rna_ee_allpause;
extern Sint32 ps2rna_iop_allpause;
extern Sint32 ps2rna_init_cnt;
extern void *ps2rna_eewk;
extern void *ps2rna_iopwk0;
extern void *ps2rna_iopwk;
extern PS2PSJ_OBJ ps2psj_obj[32];
extern Sint8 ps2psj_sjuni_eewk[32][256];
extern ADXRNA_OBJ ps2rna_obj[16];
extern DTX ps2rna_dtx;
extern Sint32 ps2rna_wklen;
extern Sint8 ps2rna_ee_work[0x8D0];
void PS2RNA_InitIopSnd();
extern ;
extern ;
extern ;
extern ;
extern char D_0021F560[];
// src: DECOMPME sK107.c PS2RNA_SetBitPerSmpl
void PS2RNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps) {
    if (bps != 16) {
        scePrintf(D_0021F560 /* "PS2RNA_SetBitPerSmpl: not support %d bps\n" */);
    }
}
