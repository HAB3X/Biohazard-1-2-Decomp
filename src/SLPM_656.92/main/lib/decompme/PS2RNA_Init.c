// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/RKO0v): RKO0v.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define PS2RNA_InitIopSnd func_0013E2D8
#define ps2rna_sndcbf func_0013DD40
#define SJ_INNER_NUM(bgn,end) ((end) - (bgn) + 1)
#define DTX_H 
#define SJR_CLT_H 
#define SCE_WRONLY 0x0002
#define TARGET_PS2 1
#define TRUE (1)
#define PS2RNA_WORK_SIZE 0x8D0
#define SJ_OFF_LSB1(val) ((((Uint32)(val)) >> (1)) << (1))
#define SJ_OFF_LSB2(val) ((((Uint32)(val)) >> (2)) << (2))
#define SJ_OFF_LSB3(val) (((Uint32)(val)) & (0xfffffff8))
#define SJ_OFF_LSB5(val) (((Uint32)(val)) & (0xffffffe0))
#define SJ_OFF_LSB6(val) (((Uint32)(val)) & (0xffffffc0))
#define SJ_OFF_LSB7(val) (((Uint32)(val)) & (0xffffff80))
#define SJ_OFF_LSB8(val) ((((Uint32)(val)) >> (8)) << (8))
#define va_start(__AP,__LASTARG) (__AP = ((char*) __builtin_next_arg (__LASTARG) - (__builtin_args_info (2) >= 8 ? 0 : (8 - __builtin_args_info (2)) * __va_reg_size)))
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
#define PS2PSJ_MAX_OBJ 32
#define SJ_FORE_BND2(ptr) SJ_BACK_BND2( ((Uint32)(ptr)) + 1)
#define SJ_FORE_BND4(ptr) SJ_BACK_BND4( ((Uint32)(ptr)) + 3)
#define SJ_FORE_BND8(ptr) SJ_BACK_BND8( ((Uint32)(ptr)) + 7)
#define XPT_TGT_EE 
#define _TYPEDEF_Float64 
#define _TYPEDEF_Sint64 
#define SJ_DEFINED 
#define __STDC_HOSTED__ 0
#define SCE_NOBUF 0x4000
#define SJCK_LEN_MAX (0x7fffffff)
#define _eekernel_h_ 
#define SJUNI_MODE_JOIN (1)
#define SJ_OFF_LSB16(val) ((((Uint32)(val)) >> (16)) << (16))
#define SCE_EXCL 0x0800
#define _TYPEDEF_Fixed32 
#define _TYPEDEF_Uint16 
#define _TYPEDEF_Uint32 
#define LIBADXE_STRUCTS_H 
#define _TYPEDEF_Uint64 
#define ExitHandler() asm("sync.l; ei")
#define SJCK_DEFINED 
#define SJX_H 
#define ADXSJD_DEFINED 
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define M2CTX 1
#define _TYPEDEF_Uint8 
#define SJ_LIN_FREE (0)
#define SJ_UngetChunk(sj,id,ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_VOID_PTR(adr) ((void *)(adr))
#define SJ_ADR_BND32(adr) SJ_FORE_BND32(adr)
#define SCE_TRUNC 0x0400
#define SCE_RDWR 0x0003
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define SJ_ERR_FATAL (-1)
#define SJ_BACK_BND16(ptr) SJ_VOID_PTR(SJ_OFF_LSB4(ptr))
#define REINTERPRET_AS_U32(_num) (*(u32 *)&(_num))
#define SJ_BACK_BND32(ptr) SJ_VOID_PTR(SJ_OFF_LSB5(ptr))
#define SJ_GetUuid(sj) (*(sj)->vtbl->GetUuid)(sj)
#define SJ_ERR_PRM (-3)
#define SCE_RDONLY 0x0001
#define __va_copy(dest,src) (dest) = (src)
#define _TYPEDEF_Sint8 
#define _STDARG_H 
#define SJ_EntryErrFunc(sj,f,o) (*(sj)->vtbl->EntryErrFunc)(sj, f, o)
#define XPT_CCS_LEND 
#define uuid_t UUID
#define __mips64 1
#define SPR 0x70000000
#define SCE_NOWAIT 0x8000
#define _SJ_H_INCLUDED 
#define NULL 0
#define SJ_IsGetChunk(sj,id,nbyte,rbyte) (*(sj)->vtbl->IsGetChunk)(sj, id, nbyte, rbyte)
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define __va_rounded_size(__TYPE) (((sizeof (__TYPE) + 8 - 1) / 8) * 8)
#define SJ_FORE_BND16(ptr) SJ_BACK_BND16(((Uint32)(ptr)) + 15)
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_FORE_BND32(ptr) SJ_BACK_BND32(((Uint32)(ptr)) + 31)
#define SCE_NBLOCK 0x0010
#define __MW_STDARG_H__ 
#define __EE__ 
#define SJ_OFF_LSB4(val) (((Uint32)(val)) & (0xfffffff0))
#define __va_next_addr(__AP,__type) ((__AP += __va_reg_size) - __va_reg_size)
#define FALSE (0)
#define SJ_GetNumData(sj,id) (*(sj)->vtbl->GetNumData)(sj, id)
#define _SIFDEV_H_DEFS 
#define SJUNI_MODE_SEPA (0)
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define SJUNI_CALC_WORK(nck) ((nck)*16)
#define TYPES_H 
#define __va_reg_size 8
#define _TYPEDEF_Char8 
#define SCE_CREAT 0x0200
#define ATTR_ALIGNED(value) 
#define ADXRNA_DEFINED 
#define va_arg(__AP,__type) ((__va_rounded_size (__type) <= __va_reg_size) ? *(__type *) (void *) __va_next_addr (__AP, __type) : (__builtin_classify_type (* (__type *) 0) >= __record_type_class ? **(__type **) (void *) __va_next_addr (__AP, __type) : *(__type *) (void *) __va_next_addr (__AP, __type)))
#define NG (-1)
#define OK (0)
#define ON (1)
#define UUID_DEFINED 
#define PS2_RNA_H 
#define SJ_PutChunk(sj,id,ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_IS_INNER(x,bgn,end) ( ((x) >= (bgn)) && ((x) <= (end)) )
#define _LANGUAGE_C 1
#define SJ_GET_ENDPOS(bgn,num) ((bgn) + (num) - 1)
#define va_end(x) ((void)0)
#define SCE_APPEND 0x0100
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
typedef void *ADXRNA;
typedef struct {
    Sint8 unk0;
    char pad1[3];
    Sint32 unk4;
    SJ unk8;
    Sint32 unkC;
    SJCK chunk;
} PS2PSJ_OBJ;
typedef PS2PSJ_OBJ *PS2PSJ;
typedef void *ADXDTX;
typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
} ADXDTX_UNK;
extern Sint32 dtx_send_sw;
void DTX_Init();
ADXDTX DTX_Create(Sint32, Sint32, Sint32, Sint32);
void DTX_SetRcvCbf(ADXDTX, void (*)(), void *);
void DTX_SetSndCbf(ADXDTX, void (*)(), void *);
void DTX_CallUrpc(Sint32, ADXDTX_UNK *, Sint32, Sint32, Sint32);
void PS2RNA_Init();
void PS2RNA_Finish();
ADXRNA PS2RNA_Create(SJ *sjo, Sint32 maxnch);
void PS2RNA_Destroy(ADXRNA rna);
void PS2RNA_SetPlaySw(ADXRNA rna, Sint32 sw);
void PS2RNA_SetTransSw(ADXRNA rna, Sint32 sw);
Sint32 PS2RNA_GetNumData(ADXRNA rna);
void PS2RNA_SetOutVol(ADXRNA rna, Sint32 vol);
void SJRMT_Init();
Sint32 SJUNI_CreateRmt(Sint32, Sint8 *, Sint32);
void SJX_Init();
Sint32 SJX_Create(SJ, Sint32, Sint32);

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
int sceOpen(const char *filename, int flag, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int nbyte);
int sceWrite(int fd, const void *buf, int nbyte);
int sceLseek(int fd, int offset, int where);
int sceSifRebootIop(const char *img);
int sceSifSyncIop();
int sceSifInitIopHeap(void);
void *sceSifAllocIopHeap(unsigned int);
int sceSifFreeIopHeap(void *);
int sceSifLoadIopHeap(const char *, void *);
void *sceSifAllocSysMemory(int, unsigned int, void *);
int sceSifFreeSysMemory(void *);
unsigned int sceSifQueryMemSize(void);
unsigned int sceSifQueryMaxFreeMemSize(void);
unsigned int sceSifQueryTotalFreeMemSize(void);
void *sceSifQueryBlockTopAddress(void *);
unsigned int sceSifQueryBlockSize(void *);
int sceSifLoadModule(const char *filename, int args, const char *argp);
int sceFsReset();
extern Char8 *volatile ps2rna_build;
extern Sint32 ps2rna_max_voice;
extern Sint32 ps2psj_iop_wksize;
extern Sint32 ps2rna_setupvoice_flag;
extern void *ps2psj_iop_work0;
extern void *ps2psj_iop_work;
extern Sint8 ps2psj_alloc_flag;
extern s32 ps2rna_psm_wksize;
extern void *ps2rna_psm_wk0;
extern Sint32 ps2rna_psm_wk;
extern Sint32 ps2rna_psm_max_voice;
extern Sint32 ps2rna_init_cnt;
extern Sint8 *ps2rna_eewk;
extern void *ps2rna_iopwk0;
extern Sint32 ps2rna_iopwk;
extern PS2PSJ_OBJ ps2psj_obj[32];
extern Sint8 ps2psj_sjuni_eewk[32][256];
extern ADXDTX ps2rna_dtx;
extern Sint32 ps2rna_wklen;
extern Sint8 ps2rna_ee_work[0x8D0];
void PS2RNA_InitIopSnd();
extern ;
extern ;
extern ;
void ps2rna_rcvcbf();
void ps2rna_sndcbf();
extern char PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x[];
extern char D_0021F3F0[];
extern char D_0021F380[];
extern char D_0021F3C8[];
// src: DECOMPME RKO0v.c PS2RNA_Init
void PS2RNA_Init() {
    ADXDTX_UNK unk;

    *ps2rna_build;

    if (ps2rna_init_cnt == 0) {
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        PS2RNA_InitIopSnd();
        ps2rna_init_psj();
        memset(ps2rna_ee_work, 0, sizeof(ps2rna_ee_work));
        ps2rna_wklen = 0x880;
        ps2rna_eewk = (Sint32) (ps2rna_ee_work + 0x40) & ~0x3F;

        if (ps2rna_iopwk0 == NULL) {
            ps2rna_iopwk0 = sceSifAllocIopHeap(PS2RNA_WORK_SIZE);

            if (ps2rna_iopwk0 == NULL) {
                scePrintf(D_0021F380 /* "PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */, PS2RNA_WORK_SIZE);
                while (1) {}
            }
        }

        scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */, PS2RNA_WORK_SIZE, ps2rna_iopwk0);
        ps2rna_iopwk = (Sint32) (ps2rna_iopwk0 + 0x40) & ~0x3F;
        ps2rna_dtx = DTX_Create(1, ps2rna_eewk, ps2rna_iopwk, ps2rna_wklen);

        if (ps2rna_dtx == NULL) {
            scePrintf(D_0021F3C8 /* "E0100302: PS2RNA_Init can't create DTX\n" */);
            while (1) {}
        }

        DTX_SetRcvCbf(ps2rna_dtx, ps2rna_rcvcbf, NULL);
        DTX_SetSndCbf(ps2rna_dtx, ps2rna_sndcbf, NULL);

        if (ps2rna_psm_wk0 == NULL) {
            ps2rna_psm_max_voice = ps2rna_max_voice;
            ps2rna_psm_wksize = (ps2rna_max_voice * 1024) + 0x40;
            ps2rna_psm_wk0 = sceSifAllocIopHeap(ps2rna_psm_wksize);

            if (ps2rna_psm_wk0 == NULL) {
                scePrintf(D_0021F3F0 /* "E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */, ps2rna_psm_wksize);
                while (1) {}
            }

            scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */, ps2rna_psm_wksize, ps2rna_psm_wk0);
        }

        unk.unk0 = ps2rna_psm_max_voice;
        ps2rna_psm_wk = unk.unk4 = (Sint32) (ps2rna_psm_wk0 + 0x3F) & ~0x3F;
        unk.unk8 = ps2rna_psm_wksize;
        DTX_CallUrpc(10, &unk, 3, 0, 0);
    }

    ps2rna_init_cnt += 1;
}
