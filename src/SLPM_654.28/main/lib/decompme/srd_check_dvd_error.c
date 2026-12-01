// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/y8to5): y8to5.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define SCE_STM_RUGO (SCE_STM_RUSR | SCE_STM_RGRP | SCE_STM_ROTH)
#define SCE_STM_FLNK (0x4 << 12)
#define SCE_EBINDMISS 0x10000
#define SCE_WRONLY 0x0002
#define SCE_STDIO_EVERSION SCE_STDIO_ERROR_ENCODE(SCE_EVERSION)
#define TARGET_PS2 1
#define HDIOC_SMARTSTAT (('H' << 8) | 9)
#define SCE_STDIO_ENXIO SCE_STDIO_ERROR_ENCODE(SCE_ENXIO)
#define TRUE (1)
#define SCE_STDIO_ERROR_ENCODE(err) SCE_ERROR_ENCODE(SCE_ERROR_PREFIX_STDIO, (err) & 0xffff)
#define FDIOC_BLKIO (('F' << 8) | 1)
#define SCE_STM_RUSR 00400
#define va_start(__AP,__LASTARG) (__AP = ((char*) __builtin_next_arg (__LASTARG) - (__builtin_args_info (2) >= 8 ? 0 : (8 - __builtin_args_info (2)) * __va_reg_size)))
#define SCE_STM_FMT (0xf << 12)
#define SCE_EMFILE 24
#define SCE_STM_FDIR (0x1 << 12)
#define PIOCATTRDEL (('p' << 8) | 4)
#define CDIOC_DISKRDY (('C' << 8) | 37)
#define IOP_IMAGE_FILE "IOPRP300.IMG"
#define SCE_SIF_TYPECHAR 0
#define SCE_SIF_TYPESHORT 1
#define CIOCSTREAMPAUSE (('c' << 8) | 13)
#define PDIOC_CLRFSCKSTAT (('P' << 8) | 5)
#define CDIOC_TRAYREQ (('C' << 8) | 33)
#define COMMON_H 
#define _TYPEDEF_Sint16 
#define _TYPEDEF_Sint32 
#define SCE_SEEK_CUR (1)
#define HDIOC_STATUS (('H' << 8) | 7)
#define SCE_MT_RDONLY 0x01
#define SCE_ECALLMISS 0x10001
#define _TYPEDEF_Float32 
#define CRI_XPTS_H 
#define SCE_STM_XUGO (SCE_STM_XUSR | SCE_STM_XGRP | SCE_STM_XOTH)
#define HIOCNSUB (('h' << 8) | 3)
#define SCE_STM_WUGO (SCE_STM_WUSR | SCE_STM_WGRP | SCE_STM_WOTH)
#define _TYPEDEF_Float16 
#define SCE_CST_SIZE 0x0004
#define XPT_TGT_EE 1
#define CDIOC_GETTOC (('C' << 8) | 135)
#define _TYPEDEF_Float64 
#define SCE_STDIO_EISDIR SCE_STDIO_ERROR_ENCODE(SCE_EISDIR)
#define SCE_STDIO_ENOENT SCE_STDIO_ERROR_ENCODE(SCE_ENOENT)
#define SCE_STM_XUSR 00100
#define SCE_STM_WOTH 00002
#define _TYPEDEF_Sint64 
#define CIOCSTREAMRESUME (('c' << 8) | 14)
#define __STDC_HOSTED__ 0
#define SCE_NOBUF 0x4000
#define HDIOC_FORMATVER (('H' << 8) | 8)
#define SCE_FSTYPE_PFS 0x0100
#define _eekernel_h_ 
#define SCE_ETYPEMISS 0x10002
#define PIOCATTRADD (('p' << 8) | 3)
#define SCE_STDIO_ENODEV SCE_STDIO_ERROR_ENCODE(SCE_ENODEV)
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
#define SCE_STDIO_EDEVICE_BROKEN SCE_STDIO_ERROR_ENCODE(SCE_EDEVICE_BROKEN)
#define _TYPEDEF_Uint64 
#define ExitHandler() asm("sync.l; ei")
#define SCE_STM_ISLNK(m) (((m) & SCE_STM_FMT) == SCE_STM_FLNK)
#define CIOCSTREAMSTAT (('c' << 8) | 15)
#define SCE_PAD_ADDRESS 0x1
#define CDIOC_BREAK (('C' << 8) | 40)
#define SCE_STM_XGRP 00010
#define SCE_STM_RGRP 00040
#define SCE_STM_ALLUGO (SCE_STM_SUID | SCE_STM_SGID | SCE_STM_SVTX | SCE_STM_RWXUGO)
#define SCE_STM_SUID 04000
#define CDIOC_INIT (('C' << 8) | 138)
#define RESIDENT_END (0)
#define SCE_MT_ROBUST 0x02
#define IOP_IMAGE_file "ioprp300.img"
#define SCE_CST_AT 0x0010
#define SCE_ENODEV 19
#define SCE_STDIO_ENOSPC SCE_STDIO_ERROR_ENCODE(SCE_ENOSPC)
#define SCE_STM_ROTH 00004
#define M2CTX 1
#define SCE_STDIO_EBADF SCE_STDIO_ERROR_ENCODE(SCE_EBADF)
#define _TYPEDEF_Uint8 
#define SCE_SEEK_SET (0)
#define PDIOC_GETFSCKSTAT (('P' << 8) | 4)
#define SCE_STDIO_ENOTDIR SCE_STDIO_ERROR_ENCODE(SCE_ENOTDIR)
#define SCE_CST_MT 0x0020
#define NO_RESIDENT_END (1)
#define HDIOC_IDLEIMM (('H' << 8) | 11)
#define PDIOC_CLOSEALL (('P' << 8) | 3)
#define SCE_STM_RWXUGO (SCE_STM_RWXU | SCE_STM_RWXG | SCE_STM_RWXO)
#define CDIOC_STATUS (('C' << 8) | 34)
#define SCE_ENXIO 6
#define SCE_TRUNC 0x0400
#define SCE_RDWR 0x0003
#define LO_16_BITS(val) (val & 0xFFFF)
#define OFF (0)
#define CDIOC_MMODE (('C' << 8) | 36)
#define SCE_MT_ERRCHECK 0x04
#define REINTERPRET_AS_U32(_num) (*(u32 *)&(_num))
#define SCE_STDIO_EMFILE SCE_STDIO_ERROR_ENCODE(SCE_EMFILE)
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
#define _STDARG_H 
#define SCE_STDIO_EFBIG SCE_STDIO_ERROR_ENCODE(SCE_EFBIG)
#define FAREWELL_END (1)
#define CDIOC_STOP (('C' << 8) | 133)
#define SVM_H 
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
#define SCE_NOWAIT 0x8000
#define SCE_STDIO_EACCES SCE_STDIO_ERROR_ENCODE(SCE_EACCES)
#define NULL 0
#define PDIOC_ZONEFREE (('P' << 8) | 2)
#define CDIOC_GETDISKTYP (('C' << 8) | 31)
#define SCE_MT_RDWR 0x00
#define PIOCALLOC (('p' << 8) | 1)
#define SCE_CST_MODE 0x0001
#define INCLUDE_RODATA(FOLDER,NAME) 
#define HI_16_BITS(val) ((val & 0xFFFF0000) >> 16)
#define __va_rounded_size(__TYPE) (((sizeof (__TYPE) + 8 - 1) / 8) * 8)
#define SCE_STM_SVTX 01000
#define SCE_STM_C 0x0008
#define SCE_STM_D 0x0020
#define SCE_STM_F 0x0010
#define SCE_STM_R 0x0001
#define SCE_STDIO_EIO SCE_STDIO_ERROR_ENCODE(SCE_EIO)
#define SCE_STM_W 0x0002
#define SCE_STM_X 0x0004
#define CDIOC_SEARCHFILE (('C' << 8) | 153)
#define CDIOC_READDVDDUALINFO (('C' << 8) | 137)
#define SCE_STDIO_ENOTEMPTY SCE_STDIO_ERROR_ENCODE(SCE_ENOTEMPTY)
#define SCE_FS_EXECUTING 0x1
#define SCE_NBLOCK 0x0010
#define __MW_STDARG_H__ 
#define SCE_STDIO_ENOMEM SCE_STDIO_ERROR_ENCODE(SCE_ENOMEM)
#define SCE_EINVAL 22
#define HDIOC_DEV9OFF (('H' << 8) | 6)
#define PIOCFREE (('p' << 8) | 2)
#define __va_next_addr(__AP,__type) ((__AP += __va_reg_size) - __va_reg_size)
#define FALSE (0)
#define _SIFDEV_H_DEFS 
#define BOOL(_expr) ((_expr) ? 1 : 0)
#define CDIOC_READCLOCK (('C' << 8) | 12)
#define SCE_SIF_TYPEINT 2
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
#define va_arg(__AP,__type) ((__va_rounded_size (__type) <= __va_reg_size) ? *(__type *) (void *) __va_next_addr (__AP, __type) : (__builtin_classify_type (* (__type *) 0) >= __record_type_class ? **(__type **) (void *) __va_next_addr (__AP, __type) : *(__type *) (void *) __va_next_addr (__AP, __type)))
#define CDIOC_SPINNOM (('C' << 8) | 128)
#define NG (-1)
#define OK (0)
#define ON (1)
#define SCE_ELOADMISS 0x10003
#define SCE_STDIO_ELOOP SCE_STDIO_ERROR_ENCODE(SCE_ELOOP)
#define SCE_EBADF 9
#define SCE_EVERSIONMISS 0x10004
#define SCE_NOWBDC 0x20000000
#define SCE_FSTYPE_EMPTY 0x0000
#define HIOCDELSUB (('h' << 8) | 2)
#define _LANGUAGE_C 1
#define va_end(x) ((void)0)
#define SCE_STM_FREG (0x2 << 12)
#define SCE_STM_ISREG(m) (((m) & SCE_STM_FMT) == SCE_STM_FREG)
#define SCE_APPEND 0x0100
#define DDIOC_MODEL (('D' << 8) | 1)
#define HDIOC_IDLE (('H' << 8) | 3)
#define HDIOC_FREESECTOR (('H' << 8) | 10)
#define SCE_STDIO_ENAMETOOLONG SCE_STDIO_ERROR_ENCODE(SCE_ENAMETOOLONG)
#define _MIPS_SZLONG 32
#define SCE_STM_ISDIR(m) (((m) & SCE_STM_FMT) == SCE_STM_FDIR)
#define SCE_STDIO_EBUSY SCE_STDIO_ERROR_ENCODE(SCE_EBUSY)
#define HDIOC_SWAPTMP (('H' << 8) | 5)
#define _TYPEDEF_Bool 
#define INCLUDE_ASM(FOLDER,NAME) 
#define SCE_STDIO_EROFS SCE_STDIO_ERROR_ENCODE(SCE_EROFS)
#define CDIOC_STANDBY (('C' << 8) | 132)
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
extern Sint32 volatile srd_history_pre;
extern Sint32 volatile srd_history;
extern Sint32 srd_host_lock;
extern ;
extern ;
extern ;
extern ;
Sint32 SRD_SceIoctl(Sint32 arg0, Sint32 arg1, void *arg2);
void SRD_SetHistory(Sint32 arg0);
void srd_wait();

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    char pad3[0x2D];
    Sint32 fd;
    Sint32 unk34;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

s32 sceCdGetError();
extern s32 volatile srd_debug_geterror;
extern s32 volatile srd_geterror_call;
extern s32 volatile srd_geterror_locked;

extern char D_0021E1A0[];
// src: DECOMPME y8to5.c srd_check_dvd_error
s32 srd_check_dvd_error(SRD srd) {
    s32 cd_err;

    if (srd_geterror_call == 0) {
        return 0;
    }
    if (srd->unk2 != 2) {
        return 0;
    }
    
    srd_debug_geterror = 1;

    if (srd_geterror_locked == 1) {
        SVM_LockRsc();
        SRD_SetHistory(0x1400);
        cd_err = sceCdGetError();
        SRD_SetHistory(0x1401);
        SVM_UnlockRsc();
    } else {
        SRD_SetHistory(0x1500);
        cd_err = sceCdGetError();
        SRD_SetHistory(0x1501);
    }
    
    srd_debug_geterror = 0;

    if ((cd_err + 1) >= 2U) {
        srd->unk34 = cd_err;
        scePrintf(D_0021E1A0 /* "SRD: Drive Error (sceCdGetError = 0x%x)\r\n" */, cd_err);
        return 1;
    }

    return 0;
}
