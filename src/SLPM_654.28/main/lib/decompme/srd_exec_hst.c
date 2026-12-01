// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/gP4sD): gP4sD.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define SCE_STM_RUGO (SCE_STM_RUSR | SCE_STM_RGRP | SCE_STM_ROTH)
#define SCECdErCMD 0x10
#define SCE_STM_FLNK (0x4 << 12)
#define SCE_EBINDMISS 0x10000
#define CdlDataEnd 0x04
#define SCE_WRONLY 0x0002
#define SCE_STDIO_EVERSION SCE_STDIO_ERROR_ENCODE(SCE_EVERSION)
#define TARGET_PS2 1
#define HDIOC_SMARTSTAT (('H' << 8) | 9)
#define SCECdErFAIL -1
#define SCE_STDIO_ENXIO SCE_STDIO_ERROR_ENCODE(SCE_ENXIO)
#define TRUE (1)
#define SCECdErCUD 0x14
#define SCE_STDIO_ERROR_ENCODE(err) SCE_ERROR_ENCODE(SCE_ERROR_PREFIX_STDIO, (err) & 0xffff)
#define _LIBCDVD_H 
#define FDIOC_BLKIO (('F' << 8) | 1)
#define SCE_STM_RUSR 00400
#define va_start(__AP,__LASTARG) (__AP = ((char*) __builtin_next_arg (__LASTARG) - (__builtin_args_info (2) >= 8 ? 0 : (8 - __builtin_args_info (2)) * __va_reg_size)))
#define SCE_STM_FMT (0xf << 12)
#define SCE_EMFILE 24
#define SCE_STM_FDIR (0x1 << 12)
#define PIOCATTRDEL (('p' << 8) | 4)
#define CDIOC_DISKRDY (('C' << 8) | 37)
#define IOP_IMAGE_FILE "IOPRP300.IMG"
#define SCECdPSCD 0x10
#define SCE_SIF_TYPECHAR 0
#define SCE_SIF_TYPESHORT 1
#define SCECdErREADCF 0xfd
#define SCECdCDDA 0xfd
#define SCECdPSCDDA 0x11
#define SCECdErEOM 0x32
#define SCECdUNKNOWN 0x05
#define CIOCSTREAMPAUSE (('c' << 8) | 13)
#define PDIOC_CLRFSCKSTAT (('P' << 8) | 5)
#define CDIOC_TRAYREQ (('C' << 8) | 33)
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define SCECdNoWriteBackDCache 0x00000002
#define _TYPEDEF_Sint32 
#define SCECdStatEmg 0x20
#define SCE_SEEK_CUR (1)
#define HDIOC_STATUS (('H' << 8) | 7)
#define SCE_MT_RDONLY 0x01
#define SCECdStatSeek 0x12
#define SCE_ECALLMISS 0x10001
#define SCECdSpinMax 0
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define SCE_STM_XUGO (SCE_STM_XUSR | SCE_STM_XGRP | SCE_STM_XOTH)
#define HIOCNSUB (('h' << 8) | 3)
#define SCECdINoD 0x01
#define SCE_STM_WUGO (SCE_STM_WUSR | SCE_STM_WGRP | SCE_STM_WOTH)
#define SCECdStatSpin 0x02
#define SCECdErSFRMTNG 0x38
#define _TYPEDEF_Float16 
#define SCE_CST_SIZE 0x0004
#define SCECdIllegalMedia 0xff
#define XPT_TGT_EE 1
#define CDIOC_GETTOC (('C' << 8) | 135)
#define _TYPEDEF_Float64 
#define SCE_STDIO_EISDIR SCE_STDIO_ERROR_ENCODE(SCE_EISDIR)
#define SCECdTrayOpen 0
#define SCE_STDIO_ENOENT SCE_STDIO_ERROR_ENCODE(SCE_ENOENT)
#define SCE_STM_XUSR 00100
#define SCE_STM_WOTH 00002
#define _TYPEDEF_Sint64 
#define CIOCSTREAMRESUME (('c' << 8) | 14)
#define __STDC_HOSTED__ 0
#define SCECdStatPause 0x0a
#define SCE_NOBUF 0x4000
#define HDIOC_FORMATVER (('H' << 8) | 8)
#define SCE_FSTYPE_PFS 0x0100
#define _eekernel_h_ 
#define CdlDataReady 0x01
#define SCE_ETYPEMISS 0x10002
#define PIOCATTRADD (('p' << 8) | 3)
#define SCECdNotReady 0x06
#define SCE_STDIO_ENODEV SCE_STDIO_ERROR_ENCODE(SCE_ENODEV)
#define SCE_EXCL 0x0800
#define CDIOC_POWEROFF (('C' << 8) | 35)
#define CDIOC_STREAMINIT (('C' << 8) | 39)
#define SCE_STDIO_EINVAL SCE_STDIO_ERROR_ENCODE(SCE_EINVAL)
#define _TYPEDEF_Fixed32 
#define PDIOC_ZONESZ (('P' << 8) | 1)
#define SCECdStatStop 0x00
#define CDIOC_SPINSTM (('C' << 8) | 129)
#define CDIOC_FSCACHEINIT (('C' << 8) | 149)
#define _TYPEDEF_Uint16 
#define CdlMAXDIR 128
#define DDIOC_OFF (('D' << 8) | 2)
#define _TYPEDEF_Uint32 
#define SCECdEXIT 0x05
#define SCE_STDIO_EDEVICE_BROKEN SCE_STDIO_ERROR_ENCODE(SCE_EDEVICE_BROKEN)
#define SCECdGDTFUNCFAIL (-1)
#define _TYPEDEF_Uint64 
#define ExitHandler() asm("sync.l; ei")
#define SCE_STM_ISLNK(m) (((m) & SCE_STM_FMT) == SCE_STM_FLNK)
#define SCECdFuncRead 1
#define STMBLK 1
#define CIOCSTREAMSTAT (('c' << 8) | 15)
#define SCECdErNORDY 0x13
#define SCE_PAD_ADDRESS 0x1
#define SCECdFuncStandby 5
#define CDIOC_BREAK (('C' << 8) | 40)
#define SCE_STM_XGRP 00010
#define SCECdErABRT 0x01
#define SCE_STM_RGRP 00040
#define CdlNoIntr 0x00
#define SCE_CdSTREAM 0x40000000
#define SCE_STM_ALLUGO (SCE_STM_SUID | SCE_STM_SGID | SCE_STM_SVTX | SCE_STM_RWXUGO)
#define SCE_STM_SUID 04000
#define CDIOC_INIT (('C' << 8) | 138)
#define SCECdErREAD 0x30
#define SCECdDVDV 0xfe
#define SCECdErOPENS 0x11
#define RESIDENT_END (0)
#define SCE_MT_ROBUST 0x02
#define IOP_IMAGE_file "ioprp300.img"
#define SCE_CST_AT 0x0010
#define SCE_ENODEV 19
#define SCE_STDIO_ENOSPC SCE_STDIO_ERROR_ENCODE(SCE_ENOSPC)
#define SCE_STM_ROTH 00004
#define M2CTX 1
#define SCECdSpinX1 2
#define SCE_STDIO_EBADF SCE_STDIO_ERROR_ENCODE(SCE_EBADF)
#define _TYPEDEF_Uint8 
#define SCE_SEEK_SET (0)
#define SCECdPS2CD 0x12
#define PDIOC_GETFSCKSTAT (('P' << 8) | 4)
#define SCE_STDIO_ENOTDIR SCE_STDIO_ERROR_ENCODE(SCE_ENOTDIR)
#define SCECdErNO 0x00
#define SCE_CST_MT 0x0020
#define btoi(b) ((b) / 16 * 10 + (b) % 16)
#define CdlMAXLEVEL 8
#define SCECdSpinStm 0
#define SCECdSpinNom 1
#define SCECdTrayClose 1
#define NO_RESIDENT_END (1)
#define HDIOC_IDLEIMM (('H' << 8) | 11)
#define PDIOC_CLOSEALL (('P' << 8) | 3)
#define SCE_STM_RWXUGO (SCE_STM_RWXU | SCE_STM_RWXG | SCE_STM_RWXO)
#define CDIOC_STATUS (('C' << 8) | 34)
#define SCE_ENXIO 6
#define SCE_TRUNC 0x0400
#define SCECdFuncSeek 4
#define SCE_RDWR 0x0003
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define CDIOC_MMODE (('C' << 8) | 36)
#define SCE_MT_ERRCHECK 0x04
#define REINTERPRET_AS_U32(_num) (*(u32 *)&(_num))
#define SCE_STDIO_EMFILE SCE_STDIO_ERROR_ENCODE(SCE_EMFILE)
#define CdlAcknowledge 0x03
#define CDIOC_GETERROR (('C' << 8) | 32)
#define REMOVABLE_RESIDENT_END (2)
#define SCE_STM_SGID 02000
#define HDIOC_FLUSH (('H' << 8) | 4)
#define CDIOC_FSCACHEDELETE (('C' << 8) | 151)
#define SCE_CST_CT 0x0008
#define SCE_STM_XOTH 00001
#define SCE_STDIO_EEXIST SCE_STDIO_ERROR_ENCODE(SCE_EEXIST)
#define PIOCATTRLOOKUP (('p' << 8) | 5)
#define SCE_RDONLY 0x0001
#define __va_copy(dest,src) (dest) = (src)
#define _TYPEDEF_Sint8 
#define SCECdErNODISC 0x12
#define _STDARG_H 
#define SCECdErPRM 0x22
#define SCE_STDIO_EFBIG SCE_STDIO_ERROR_ENCODE(SCE_EFBIG)
#define FAREWELL_END (1)
#define STMNBLK 0
#define CDIOC_STOP (('C' << 8) | 133)
#define SCECdTrayCheck 2
#define SCECdNODISC 0x00
#define SVM_H 
#define SCE_STM_RWXG 00070
#define SCECdFuncGetToc 3
#define SCE_STM_RWXO 00007
#define SCE_STM_RWXU 00700
#define CDIOC_TRYCNT (('C' << 8) | 130)
#define __mips64 1
#define SCECdSpinDvdDL0 0
#define SCECdDETCT 0x01
#define SCE_SEEK_END (2)
#define CdlDiskError 0x05
#define SCE_CST_PRVT 0x0040
#define SPR 0x70000000
#define SCECdErILI 0x21
#define HDIOC_MAXSECTOR (('H' << 8) | 1)
#define PIOCATTRREAD (('p' << 8) | 6)
#define SCE_NOWAIT 0x8000
#define SCECdFuncStop 6
#define SCE_STDIO_EACCES SCE_STDIO_ERROR_ENCODE(SCE_EACCES)
#define NULL 0
#define SCECdErIPI 0x20
#define PDIOC_ZONEFREE (('P' << 8) | 2)
#define CDIOC_GETDISKTYP (('C' << 8) | 31)
#define SCE_MT_RDWR 0x00
#define PIOCALLOC (('p' << 8) | 1)
#define SCE_CST_MODE 0x0001
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define __va_rounded_size(__TYPE) (((sizeof (__TYPE) + 8 - 1) / 8) * 8)
#define SCECdErTRMOPN 0x31
#define SCE_STM_SVTX 01000
#define CdlMAXFILE 64
#define SCE_STM_C 0x0008
#define SCE_STM_D 0x0020
#define SCE_STM_F 0x0010
#define SCE_STM_R 0x0001
#define SCE_STDIO_EIO SCE_STDIO_ERROR_ENCODE(SCE_EIO)
#define SCE_STM_W 0x0002
#define SCE_STM_X 0x0004
#define SCECdSecS2328 1
#define SCECdSecS2340 2
#define CdlMAXTOC 100
#define CDIOC_READDVDDUALINFO (('C' << 8) | 137)
#define SCE_STDIO_ENOTEMPTY SCE_STDIO_ERROR_ENCODE(SCE_ENOTEMPTY)
#define SCECdSecS2352 0
#define SCE_FS_EXECUTING 0x1
#define SCE_NBLOCK 0x0010
#define __MW_STDARG_H__ 
#define SCE_STDIO_ENOMEM SCE_STDIO_ERROR_ENCODE(SCE_ENOMEM)
#define SCE_EINVAL 22
#define HDIOC_DEV9OFF (('H' << 8) | 6)
#define PIOCFREE (('p' << 8) | 2)
#define __va_next_addr(__AP,__type) ((__AP += __va_reg_size) - __va_reg_size)
#define FALSE (0)
#define CDIOC_SEARCHFILE (('C' << 8) | 153)
#define _SIFDEV_H_DEFS 
#define SCECdFuncPause 7
#define SCECdStatRead 0x06
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define SCE_SIF_TYPEINT 2
#define CDIOC_PAUSE (('C' << 8) | 134)
#define CDIOC_READCLOCK (('C' << 8) | 12)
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
#define va_arg(__AP,__type) ((__va_rounded_size (__type) <= __va_reg_size) ? *(__type *) (void *) __va_next_addr (__AP, __type) : (__builtin_classify_type (* (__type *) 0) >= __record_type_class ? **(__type **) (void *) __va_next_addr (__AP, __type) : *(__type *) (void *) __va_next_addr (__AP, __type)))
#define CDIOC_SPINNOM (('C' << 8) | 128)
#define NG (-1)
#define SCECdNoCheckReady 0x00000001
#define OK (0)
#define ON (1)
#define SCECdFuncReadCDDA 2
#define SCE_ELOADMISS 0x10003
#define SCECdPS2DVD 0x14
#define SCE_STDIO_ELOOP SCE_STDIO_ERROR_ENCODE(SCE_ELOOP)
#define SCECdSecS2048 0
#define SCECdIllgalMedia 0xff
#define SCECdCD 1
#define SCE_EBADF 9
#define SCE_EVERSIONMISS 0x10004
#define SCE_NOWBDC 0x20000000
#define SCE_FSTYPE_EMPTY 0x0000
#define HIOCDELSUB (('h' << 8) | 2)
#define SCECdErREADCFR 0xfe
#define _LANGUAGE_C 1
#define va_end(x) ((void)0)
#define SCE_STM_FREG (0x2 << 12)
#define SCE_STM_ISREG(m) (((m) & SCE_STM_FMT) == SCE_STM_FREG)
#define SCE_APPEND 0x0100
#define DDIOC_MODEL (('D' << 8) | 1)
#define SCECdPS2CDDA 0x13
#define HDIOC_IDLE (('H' << 8) | 3)
#define HDIOC_FREESECTOR (('H' << 8) | 10)
#define SCE_CdCACHE 0x10000000
#define SCE_STDIO_ENAMETOOLONG SCE_STDIO_ERROR_ENCODE(SCE_ENAMETOOLONG)
#define itob(i) ((i) / 10 * 16 + (i) % 10)
#define _MIPS_SZLONG 32
#define SCE_STM_ISDIR(m) (((m) & SCE_STM_FMT) == SCE_STM_FDIR)
#define SCE_STDIO_EBUSY SCE_STDIO_ERROR_ENCODE(SCE_EBUSY)
#define SCECdComplete 0x02
#define HDIOC_SWAPTMP (('H' << 8) | 5)
#define _TYPEDEF_Bool 
#define INCLUDE_ASM(FOLDER,NAME) 
#define SCECdDVD 2
#define SCE_STDIO_EROFS SCE_STDIO_ERROR_ENCODE(SCE_EROFS)
#define SCECdFuncBreak 8
#define CDIOC_STANDBY (('C' << 8) | 132)
#define SCECdINIT 0x00
#define SCECdStatShellOpen 0x01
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
void SVM_Lock();
void SVM_Unlock();
void SVM_CallErr(const Char8 *format, ...);
void SVM_SetCbErr(void (*callback)(void *, Char8 *), void *object);
Sint32 SVM_SetCbSvr(Sint32, Sint32 (*)(void *), void *);
void SVM_SetCbSvrId(Sint32, Sint32, Sint32 (*)(void *), void *);
void SVM_DelCbSvr(Sint32 svtype, Sint32 id);
void SVM_SetCbLock(void (*func)(void *), void *object);
void SVM_SetCbUnlock(void (*func)(void *), void *object);
void SVM_Finish();
Sint32 SVM_ExecSvrMain();
Sint32 SVM_TestAndSet(Sint32 *mem);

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
typedef void (*CdlCB)(u_char, u_char *);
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
sceCdlLOCCD *sceCdIntToPos(int i, sceCdlLOCCD *p);
int sceCdPosToInt(sceCdlLOCCD *p);
int sceCdSearchFile(sceCdlFILE *fp, const char *name);
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);
int sceCdRead(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode);
int sceCdReadIOPm(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode);
int sceCdReadChain(u_int *read_tag, sceCdRMode *mode);
int *sceCdCallback(void (*func)(int));
int *sceCdPOffCallback(void (*func)(void *), void *addr);
int sceCdTrayReq(int param, u_int *traychk);
u_int sceCdGetReadPos(void);
int sceCdSync(int mode);
int sceCdInit(int init_mode);
int sceCdInitEeCB(int cb_prio, void *stack_addr, int stack_size);
int sceCdDiskReady(int mode);
int sceCdGetError(void);
int sceCdGetDiskType(void);
int sceCdGetDiskType2(void);
int sceCdStatus(void);
int sceCdBreak(void);
int sceCdGetToc(u_char *toc);
int sceCdSeek(u_int lbn);
int sceCdStandby(void);
int sceCdStop(void);
int sceCdPause(void);
int sceCdStInit(u_int bufmax, u_int bankmax, u_int iop_bufaddr);
int sceCdStStart(u_int lbn, sceCdRMode *mode);
int sceCdStSeek(u_int lbn);
int sceCdStSeekF(u_int lbn);
int sceCdStStop(void);
int sceCdStRead(u_int size, u_int *buf, u_int mode, u_int *err);
int sceCdStPause(void);
int sceCdStResume(void);
int sceCdStStat(void);
int sceCdReadClock(sceCdCLOCK *rtc);
int sceCdMmode(int media);
int sceCdChangeThreadPriority(int prio);
int sceCdPowerOff(int *stat);
u_int sceCdSetEEReadMode(u_int mode);
int sceCdReadDvdDualInfo(int *on_dual, u_int *layer1_start);
void *sceCdGetErxEntries(void);
int sceCdDriveCheckForErxLoading(int *rdy, u_int *dtype);
int sceCdReadCDDA(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode);
int sceCdCtrlADout(int param, int *stat);
int sceCddaStInit(u_int bufmax, u_int bankmax, u_int iop_bufaddr, int datapattern);
int sceCddaStStart(u_int lbn, sceCdRMode *mode);
int sceCddaStSeek(u_int lbn);
int sceCddaStSeekF(u_int lbn);
int sceCddaStStop(void);
int sceCddaStRead(u_int size, u_int *buf, u_int mode, u_int *err);
int sceCddaStStat(void);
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

typedef struct {
    /* 0x00 */ s8 unk0;
    /* 0x01 */ s8 unk1;
    /* 0x02 */ s8 unk2;
    /* 0x03 */ char pad3[1];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ void* unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ void* unk18;                         /* inferred */
    /* 0x1C */ char pad1C[4];
    /* 0x20 */ s32 unk20;                           /* inferred */
    /* 0x24 */ char pad24[4];
    /* 0x28 */ s64 unk28;                           /* inferred */
    /* 0x30 */ s32 fd;
    /* 0x34 */ s32 unk34;
} SRD_OBJ;

typedef SRD_OBJ *SRD;
extern Sint32 volatile srd_geterror_locked;
extern Sint32 volatile srd_geterror_call;
extern Sint32 volatile srd_debug_geterror;
extern Sint32 volatile srd_history_pre;
extern Sint32 volatile srd_history;
extern Sint32 srd_host_lock;
extern ;
void SRD_SetHistory(Sint32 arg0);
Sint32 srd_check_dvd_error(SRD srd);
extern ;
Sint32 SRD_SceRead(Sint32 fd, void *buf, Sint32 nbyte);
Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void *arg2);
void srd_exec_hst(SRD srd);
void srd_wait_hst(SRD srd);
Sint64 SRD_SceLseek(Sint32 fd, Sint64 offset, Sint32 whence);
extern s32 volatile srd_debug_rdbg_cnt;
extern s32 volatile srd_debug_rded_cnt;

// src: DECOMPME gP4sD.c srd_exec_hst
void srd_exec_hst(SRD srd) {
    s32 sp;
    s64 offset;

    if (srd->unk4 == 1) {
        switch (srd->unk2) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;

        case 2:
            srd_wait_hst(srd);
            srd->unk2 = 0;
            srd_debug_rded_cnt += 1;
            /* fallthrough */

        case 1:
        case 3:
        case 9:
            srd->unk2 = 0;
            break;
        }

        srd->unk4 = 0;
    }

    switch (srd->unk2) {
    case 1:
        SRD_SetHistory(0x2000);
        offset = SRD_SceLseek(srd->fd, (srd->unk28 << 11), 0);
        SRD_SetHistory(0x2001);

        if (offset < 0) {
            srd->unk2 = 9;
            srd->unk34 = offset;
        }
        
        SRD_SetHistory(0x2100);
        offset = SRD_SceRead(srd->fd, srd->unk18, srd->unk20);
        SRD_SetHistory(0x2101);
        
        if (offset >= 0) {
            srd->unk2 = 2;
            srd_debug_rdbg_cnt += 1;
        } else {
            srd->unk2 = 9;
            srd->unk34 = offset;
        }

        break;
    }

    switch (srd->unk2) {
    case 2:
        SRD_SetHistory(0x2200);

        if (SRD_SceIoctl(srd->fd, 1, &sp) < 0) {
            SRD_SetHistory(0x2201);
            srd->unk2 = 9;
            srd->unk34 = -1;
        } else {
            SRD_SetHistory(0x2202);

            if (sp == 0) {
                srd->unk2 = 3;
                srd_debug_rded_cnt += 1;
            }
        }

        break;
    }
}
