// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/filestub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define __ps2_klibinfo__ D_001F0320
#define _fswildcard D_001F03F0
#define sceChdir func_0011A888
#define sceDelDrv func_00119F10
#define sceRmdir func_00119B60
#define sceUmount func_0011ACB0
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


/* Takes the send buffer for one call; the command number is unused. */
int _sceFsWaitS(int cmd);


void _sceFsSigSema(void);

scePowerOffFunc scePowerOffHandler(scePowerOffFunc func, void *data);

void _sceFs_Poff_Intr(void *packet, void *harg);

int sceFsInit(void);

extern char *_fswildcard;


/* Nonzero when fileio's version differs from libkernl's and neither is the wildcard. */
// src: DW4 src/sony/libkernl/filestub.c _fs_version
int _fs_version(void) {
    char *expected = &__ps2_klibinfo__[12];
    char *version = _fsversion;
    int result = 0;
    if (memcmp(version, expected, 4) != 0 && memcmp(version, _fswildcard, 4) != 0) {
        result = memcmp(expected, _fswildcard, 4) != 0;
    }
    return result;
}


int sceFsReset(void);


// src: DW4 src/sony/libkernl/filestub.c sceOpen
int sceOpen(const char *name, int flag, ...) {
    FsOpenCallRequest *req = (FsOpenCallRequest *)&_send_data;
    _sceFsIob *io;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int index;
    int mode;
    int i;
    _sceFsWaitS(FS_OPEN);
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return SCE_EVERSION;
    }
    io = new_iob();
    if (io == 0) {
        _sceFsSigSema();
        return SCE_ENODEV;
    }
    mode = FIRST_VARARG(flag, int);
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    req->flag = flag & 0x7fffffff;
    req->mode = mode;
    index = io - _iob;
    req->iob = index;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    if (sceSifCallRpc(&_cd, FS_OPEN, 0, &_send_data, sizeof(FsOpenCallRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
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
    WaitSema(sema);
    DeleteSema(sema);
    if (result < 0) {
        WaitSema(_fs_iob_semid);
        io->mode = 0;
        SignalSema(_fs_iob_semid);
        return result;
    }
    sent = index;
    WaitSema(_fs_iob_semid);
    io->fd = result;
    io->mode |= flag;
    SignalSema(_fs_iob_semid);
    return sent;
}


int sceClose(int fd);

int sceLseek(int fd, int offset, int whence);


int sceRead(int fd, void *buf, int size);

int sceWrite(int fd, const void *buf, int size);

int sceIoctl(int fd, int cmd, void *arg);


int sceIoctl2(int fd, int cmd, void *arg, unsigned int arglen, void *buf, unsigned int buflen);


/* The calls that send one path: remove, rmdir, dopen, deldrv, chdir, umount. */
int _sceCallCode(const char *name, int cmd);


int sceRemove(const char *name);


int sceMkdir(const char *name, int mode);


// src: DW4 src/sony/libkernl/filestub.c sceRmdir
int sceRmdir(const char *name) {
    return _sceCallCode(name, FS_RMDIR);
}


int sceFormat(const char *device, const char *blockdev, const void *arg, int arglen);


int sceAddDrv(void *device);


// src: DW4 src/sony/libkernl/filestub.c sceDelDrv
int sceDelDrv(const char *name) {
    return _sceCallCode(name, FS_DELDRV);
}


int sceDopen(const char *name);


int sceDclose(int fd);


int sceDread(int fd, void *buf);


int sceGetstat(const char *name, void *stat);


int sceChstat(const char *name, const FsStatBlock *stat, unsigned int mask);


int sceRename(const char *from, const char *to);


// src: DW4 src/sony/libkernl/filestub.c sceChdir
int sceChdir(const char *name) {
    return _sceCallCode(name, FS_CHDIR);
}


int sceSync(const char *device, int flag);


int sceMount(const char *device, const char *blockdev, int flag, const void *arg, int arglen);


// src: DW4 src/sony/libkernl/filestub.c sceUmount
int sceUmount(const char *device) {
    return _sceCallCode(device, FS_UMOUNT);
}

long long sceLseek64(int fd, long long offset, int whence);


int sceDevctl(const char *name, int cmd, const void *arg, unsigned int arglen, void *buf, unsigned int buflen);


/* Takes the send buffer under FS_RENAME's number, as Sony's code does. */
int sceSymlink(const char *existing, const char *newname);


/* Takes the send buffer under FS_RENAME's number and sends a rename-sized request, as Sony's code does. */
int sceReadlink(const char *name, void *buf, unsigned int buflen);
