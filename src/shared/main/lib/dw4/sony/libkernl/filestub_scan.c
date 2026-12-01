// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/filestub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/support/eekernel.h"
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libkernl.h"
#include "dw4/string.h"

#define FS_MAX_IOB 32
#define FS_PATH_MAX 1024

#define FS_OPEN 0
#define FS_CLOSE 1
#define FS_READ 2
#define FS_WRITE 3
#define FS_LSEEK 4
#define FS_IOCTL 5
#define FS_REMOVE 6
#define FS_MKDIR 7
#define FS_RMDIR 8
#define FS_DOPEN 9
#define FS_DCLOSE 10
#define FS_DREAD 11
#define FS_GETSTAT 12
#define FS_CHSTAT 13
#define FS_FORMAT 14
#define FS_ADDDRV 15
#define FS_DELDRV 16
#define FS_RENAME 17
#define FS_CHDIR 18
#define FS_SYNC 19
#define FS_MOUNT 20
#define FS_UMOUNT 21
#define FS_DEVCTL 23
#define FS_SYMLINK 24
#define FS_READLINK 25
#define FS_IOCTL2 26
#define FS_LSEEK64 22
#define FS_POWEROFF 27
#define FS_INIT 255

#define FS_SERVER 0x80000001
#define FS_CMD_RCV 0x80000011
#define FS_CMD_POFF 0x80000013

#define FS_RCV_SLOT 1088

#define UNCACHED_WORD(p) (*(int *)((unsigned int)(p) | 0x20000000))

#define FIRST_VARARG(last, type) (*(type *)((char *)__builtin_next_arg(last) - 6 * 8))

#define SCE_NOWAIT 0x8000
#define SCE_NOWBDC 0x20000000
#define SCE_FS_EXECUTING 1
#define FS_IOCTL_RESULT 2
#define FS_IOCTL_RESULT64 3

#define SCE_ENXIO (-6)
#define SCE_E2BIG (-7)
#define SCE_EBADF (-9)
#define SCE_EAGAIN (-11)
#define SCE_ENODEV (-19)
#define SCE_EINVAL (-22)
#define SCE_EFSINIT (-65537)
#define SCE_EVERSION (-65540)

#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

#define FS_NOWAIT_SLOTS 32

typedef struct {
    int fd;
    int mode;
    int pad[2];
} _sceFsIob;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    int mode;
    char name[FS_PATH_MAX];
} FsOpenRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    unsigned int flag;
    int mode;
    char name[FS_PATH_MAX];
    int iob;
} FsOpenCallRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    char name[FS_PATH_MAX];
} FsPathRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int mode;
    char name[FS_PATH_MAX];
} FsMkdirRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    void *stat;
    unsigned char name[FS_PATH_MAX];
} FsGetstatRequest;

typedef struct {
    char bytes[64];
} FsStatBlock;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    unsigned int mask;
    FsStatBlock stat;
    unsigned char name[FS_PATH_MAX];
} FsChstatRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    int offset;
    int whence;
    int iob;
} FsLseekRequest;

typedef struct {
    int sema;
    long long *result;
    int resultSize;
    int fd;
    long long offset;
    int whence;
    int iob;
} FsLseek64Request;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    void *buf;
    unsigned int size;
    int unused;
    int iob;
} FsReadRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    const void *buf;
    unsigned int size;
    unsigned int headSize;
    char head[16];
    int iob;
} FsWriteRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    void *buf;
} FsDreadRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    void *device;
} FsAddDrvRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    char from[FS_PATH_MAX];
    char to[FS_PATH_MAX];
} FsRenameRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    char device[FS_PATH_MAX];
    char path[FS_PATH_MAX];
    char arg[FS_PATH_MAX];
    int arglen;
} FsFormatRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    char device[FS_PATH_MAX];
    char path[FS_PATH_MAX];
    char arg[FS_PATH_MAX];
    int flag;
    int arglen;
} FsMountRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    char name[FS_PATH_MAX];
    char arg[FS_PATH_MAX];
    int cmd;
    unsigned int arglen;
    void *buf;
    unsigned int buflen;
} FsDevctlRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    unsigned int buflen;
    void *buf;
    char name[FS_PATH_MAX];
} FsReadlinkRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    int cmd;
    char arg[FS_PATH_MAX];
    void *buf;
    unsigned int buflen;
    unsigned int arglen;
} FsIoctl2Request;

typedef struct {
    char bytes[FS_PATH_MAX];
} FsIoctlArg;

typedef void (*scePowerOffFunc)(void *data);

typedef struct {
    scePowerOffFunc func;
    void *data;
} FsPowerOffData;

typedef struct {
    char bytes[324];
} FsDirentBlock;

int sceFsInit(void);
void _sceFs_Rcv_Intr(sceSifCmdHdr *packet);
void _sceFs_Poff_Intr(void *packet, void *harg);

typedef struct {
    int headSize;
    int tailSize;
    char *head;
    char *tail;
    char headData[64];
    char tailData[64];
} FsReadReply;

extern volatile int _sceFs_q[FS_NOWAIT_SLOTS];

extern int ee_retbuf_sel;
extern int _fs_init;
extern int _fs_rcv_bufdbl;
extern int _fs_semid;
extern int _fs_iob_semid;
extern int _fs_fsq_semid;

extern union {
    FsOpenRequest open;
    FsMountRequest mount;
} _send_data;
extern int _rcv_data_rpc[16];
extern char _rcv_data_cmd[2][FS_RCV_SLOT];
extern _sceFsIob _iob[FS_MAX_IOB];
extern sceSifClientData _cd;
extern char _fsversion[4];
extern char _sif_FsRcv_Data[64];
extern FsPowerOffData _sif_FsPoff_Data;
extern void *sceCbPoff_Gp;

#define FS_QUEUE_NOWAIT(req) \
    { \
        WaitSema(_fs_fsq_semid); \
        for (i = 0; i < FS_NOWAIT_SLOTS; i++) { \
            if (_sceFs_q[i] == -1) { \
                _sceFs_q[i] = (req)->sema; \
                (req)->sema = -(req)->sema; \
                break; \
            } \
        } \
        SignalSema(_fs_fsq_semid); \
    }

void _sceFsIobSemaMK(void);

_sceFsIob *new_iob(void);

_sceFsIob *get_iob(unsigned int fd);

void _sceFs_Rcv_Intr(sceSifCmdHdr *packet);

void _sceFsSemInit(void);

int _sceFsWaitS(int cmd);

void _sceFsSigSema(void);

scePowerOffFunc scePowerOffHandler(scePowerOffFunc func, void *data);

void _sceFs_Poff_Intr(void *packet, void *harg);

int sceFsInit(void);

extern char *_fswildcard;

int _fs_version(void);

int sceFsReset(void);

int sceOpen(const char *name, int flag, ...);

int sceClose(int fd);


// src: DW4 src/sony/libkernl/filestub.c sceLseek
int sceLseek(int fd, int offset, int whence) {
    _sceFsIob *io = get_iob(fd);
    FsLseekRequest *req = (FsLseekRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int mode;
    int i;
    _sceFsWaitS(FS_LSEEK);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->fd = io->fd;
    req->offset = offset;
    req->whence = whence;
    req->iob = io - _iob;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (sceSifCallRpc(&_cd, FS_LSEEK, 0, &_send_data, sizeof(FsLseekRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* matching construct: manual spelling search — keeps gcse from reusing the first test's result */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

int sceRead(int fd, void *buf, int size);


// src: DW4 src/sony/libkernl/filestub.c sceWrite
int sceWrite(int fd, const void *buf, int size) {
    _sceFsIob *io = get_iob(fd);
    FsWriteRequest *req = (FsWriteRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int mode;
    int headSize;
    int i;
    int j;
    _sceFsWaitS(FS_WRITE);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->fd = io->fd;
    req->iob = io - _iob;
    req->size = size;
    req->buf = buf;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (((unsigned int)buf & 0xf) == 0) {
        headSize = 0;
    } else {
        headSize = (((unsigned int)buf >> 4) << 4) + 16 - (unsigned int)buf;
    }
    if (size < headSize) {
        headSize = size;
    }
    if (!(mode & SCE_NOWBDC)) {
        sceSifWriteBackDCache((void *)buf, size);
    }
    buf = UNCACHED(buf);
    req->headSize = headSize;
    for (j = 0; j < headSize; j++) {
        req->head[j] = ((const char *)buf)[j];
    }
    if (sceSifCallRpc(&_cd, FS_WRITE, 0, &_send_data, sizeof(FsWriteRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* matching construct: manual spelling search — keeps gcse from reusing the first test's result */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

int sceIoctl(int fd, int cmd, void *arg);

int sceIoctl2(int fd, int cmd, void *arg, unsigned int arglen, void *buf, unsigned int buflen);

int _sceCallCode(const char *name, int cmd);

int sceRemove(const char *name);

int sceMkdir(const char *name, int mode);

int sceRmdir(const char *name);

int sceFormat(const char *device, const char *blockdev, const void *arg, int arglen);

int sceAddDrv(void *device);

int sceDelDrv(const char *name);

int sceDopen(const char *name);

int sceDclose(int fd);

int sceDread(int fd, void *buf);

int sceGetstat(const char *name, void *stat);

int sceChstat(const char *name, const FsStatBlock *stat, unsigned int mask);

int sceRename(const char *from, const char *to);

int sceChdir(const char *name);

int sceSync(const char *device, int flag);

int sceMount(const char *device, const char *blockdev, int flag, const void *arg, int arglen);

int sceUmount(const char *device);


// src: DW4 src/sony/libkernl/filestub.c sceLseek64
long long sceLseek64(int fd, long long offset, int whence) {
    _sceFsIob *io = get_iob(fd);
    FsLseek64Request *req = (FsLseek64Request *)&_send_data;
    struct SemaParam param;
    long long result;
    int sema;
    int sent;
    int mode;
    int i;
    _sceFsWaitS(FS_LSEEK64);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->fd = io->fd;
    req->offset = offset;
    req->whence = whence;
    req->iob = io - _iob;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 8;
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (sceSifCallRpc(&_cd, FS_LSEEK64, 0, &_send_data, sizeof(FsLseek64Request), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* matching construct: manual spelling search — keeps gcse from reusing the first test's result */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

int sceDevctl(const char *name, int cmd, const void *arg, unsigned int arglen, void *buf, unsigned int buflen);

int sceSymlink(const char *existing, const char *newname);

int sceReadlink(const char *name, void *buf, unsigned int buflen);
