// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > filestub.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/filestub.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define __ps2_klibinfo__ D_001EC2A0
#include "sdk/libkernl/eekernel.h"
#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define FS_MAX_IOB 32
#define FS_PATH_MAX 1024
#define FS_OPEN 0
#define FS_CLOSE 1
#define FS_READ 2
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
#define UNCACHED_WORD(p) (*(int *)((unsigned int)(p) | 0x20000000))
#define FIRST_VARARG(last, type) (*(type *)((char *)__builtin_next_arg(last) - 6 * 8))
#define SCE_NOWAIT 0x8000
#define SCE_NOWBDC 0x20000000
#define SCE_E2BIG (-7)
#define SCE_EBADF (-9)
#define SCE_EAGAIN (-11)
#define SCE_ENODEV (-19)
#define SCE_EINVAL (-22)
#define SCE_EVERSION (-65540)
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

int sceFsInit(void);

extern volatile int _sceFs_q[FS_NOWAIT_SLOTS];

extern int _fs_init;

extern int _fs_semid;

extern int _fs_iob_semid;

extern int _fs_fsq_semid;

extern union {
    FsOpenRequest open;
    FsMountRequest mount;
} _send_data;

extern int _rcv_data_rpc[16];

extern _sceFsIob _iob[FS_MAX_IOB];

extern sceSifClientData _cd;

extern char _fsversion[4];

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

/* Finds a free record in the file library's table of 32 open files and marks it taken. Out: the record, or 0 when 32
   files are already open.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c new_iob
_sceFsIob *new_iob(void)  {
    _sceFsIob *io;
    /* Take the table's lock (making it on first use). */
    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    /* Take the first record not in use, let go of the lock, and return it. */
    for (io = _iob; io < _iob + FS_MAX_IOB; io++) {
        if (io->mode == 0) {
            /* 0x10000000: the "taken" mark, until the open fills in the real mode. */
            io->mode = 0x10000000;
            SignalSema(_fs_iob_semid);
            return io;
        }
    }
    /* None free: let go of the lock. */
    SignalSema(_fs_iob_semid);
    return 0;
}

/* Gives the open-file record for a file number. In: `fd`, the number. Out: the record, or 0 when the number is not 0
   to 31.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c get_iob
_sceFsIob *get_iob(unsigned int fd)  {
    _sceFsIob *io;
    /* The table's lock is held while looking. */
    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    if (fd >= FS_MAX_IOB) {
        SignalSema(_fs_iob_semid);
        return 0;
    }
    io = &_iob[fd];
    SignalSema(_fs_iob_semid);
    return io;
}

/* Makes the lock that keeps file requests one at a time, the first time it is needed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c _sceFsSemInit
void _sceFsSemInit(void)  {
    struct SemaParam param;
    if (_fs_semid == -1) {
        param.initCount = 1;
        param.maxCount = 1;
        param.option = 0;
        _fs_semid = CreateSema(&param);
    }
}

/* Takes the file library's lock before a file request is built, so two requests cannot be built at once. In: `cmd` is
   not used. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c _sceFsWaitS
int _sceFsWaitS(int cmd)  {
    _sceFsSemInit();
    WaitSema(_fs_semid);
    return 0;
}

/* Lets go of the file library's lock, so the next file request can start.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c _sceFsSigSema
void _sceFsSigSema(void)  {
    SignalSema(_fs_semid);
}

int sceFsInit(void);

extern char *_fswildcard;

/* Checks that the file service on the second processor is the version this library was built for. Out: 0 when they
   match or either side accepts any version; non-zero when they differ.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in filestub_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c _fs_version
int _fs_version(void)  {
    /* The library's version letters sit 12 bytes into the kernel library's information text (__ps2_klibinfo__). */
    char *expected = &__ps2_klibinfo__[12];
    char *version = _fsversion;
    int result = 0;
    if (memcmp(version, expected, 4) != 0 && memcmp(version, _fswildcard, 4) != 0) {
        result = memcmp(expected, _fswildcard, 4) != 0;
    }
    return result;
}

/* Makes the file library forget its connection to the second processor. Needed after that processor is restarted, so
   the next file request connects afresh. Out: 0.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceFsReset
int sceFsReset(void)  {
    _fs_init = 0;
    memset(_fsversion, 0, 4);
    return 0;
}

/* Opens a file or device by name, for example a file on the disc ("cdrom0:...") or on the developer's PC
   ("host0:...").
   In: `name`; `flag`, how to open it (read, write, create, no-wait); after it, an optional mode for a new file.
   Out: a file number from 0 to 31 for the other file functions, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in filestub_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceOpen
int sceOpen(const char *name, int flag, ...)  {
    FsOpenCallRequest *req = (FsOpenCallRequest *)&_send_data;
    _sceFsIob *io;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int index;
    int mode;
    int i;
    /* Step 1. Take the library's lock, start the library on first use, and check the file service's version. */
    _sceFsWaitS(FS_OPEN);
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return SCE_EVERSION;
    }
    /* Step 2. Take a free open-file record. None free: give up (SCE_ENODEV, error -19). */
    io = new_iob();
    if (io == 0) {
        _sceFsSigSema();
        return SCE_ENODEV;
    }
    /* Step 3. Build the request: the name (cut to the room there is), how to open it, and which record it is for. */
    /* The third input, the new file's permission mode (who may read or write it), is optional; the FIRST_VARARG macro
       at the top of this file reads it from where it would be. */
    mode = FIRST_VARARG(flag, int);
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    /* The top bit of `flag` is cleared before it goes to the second processor. */
    req->flag = flag & 0x7fffffff;
    req->mode = mode;
    index = io - _iob;
    req->iob = index;
    /* Step 4. Make a lock for the answer and note where the answer should go. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 5. Send the request. If sending fails, give up. */
    if (sceSifCallRpc(&_cd, FS_OPEN, 0, &_send_data, sizeof(FsOpenCallRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 6. The second processor says at once whether it took the request. If not, give up. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 7. Sleep until the answer arrives. */
    WaitSema(sema);
    DeleteSema(sema);
    /* Step 8. The open failed: free the record and pass the error on. */
    if (result < 0) {
        WaitSema(_fs_iob_semid);
        io->mode = 0;
        SignalSema(_fs_iob_semid);
        return result;
    }
    /* Step 9. It worked: store the other side's file number and the open mode in the record, and return the record's
       number. */
    sent = index;
    WaitSema(_fs_iob_semid);
    io->fd = result;
    io->mode |= flag;
    SignalSema(_fs_iob_semid);
    return sent;
}

/* Closes an open file and frees its record. In: `fd`, the file number. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceClose
int sceClose(int fd)  {
    FsOpenRequest *req = &_send_data.open;
    _sceFsIob *io;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    /* Step 1. Find the record and take the library's lock. The library must be started and the file open. */
    io = get_iob(fd);
    _sceFsWaitS(FS_CLOSE);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || io->mode == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    /* Step 2. Build the request and make a lock for the answer. */
    req->fd = io->fd;
    req->mode = io - _iob;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    /* Step 3. Send the request. If sending fails, give up. */
    /* 20 bytes: the request's first five four-byte numbers (lock, answer place, answer size, file, record). */
    if (sceSifCallRpc(&_cd, FS_CLOSE, 0, req, 20, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 4. Free the record. Then check the second processor took the request. */
    io->mode = 0;
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 5. Sleep until the answer arrives and pass on any error. */
    WaitSema(sema);
    DeleteSema(sema);
    if (result < 0) {
        return result;
    }
    return 0;
}

/* Reads bytes from an open file into memory. In: `fd`, the file number; `buf`, where to put them; `size`, how many.
   Out: how many were read, or a negative error number. For a file opened "no-wait" it returns 0 at once and the bytes
   arrive later.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceRead
int sceRead(int fd, void *buf, int size)  {
    _sceFsIob *io = get_iob(fd);
    FsReadRequest *req = (FsReadRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int mode;
    int i;
    /* Step 1. Take the library's lock. The library must be started and the file open. */
    _sceFsWaitS(FS_READ);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    /* Step 2. Build the request: which file, where the bytes go, how many. */
    req->fd = io->fd;
    req->iob = io - _iob;
    req->buf = buf;
    req->size = size;
    /* Step 3. Make a lock for the answer and note where the answer should go. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    /* Step 4. For a no-wait file, add the request to the list of open no-wait requests. Then write the request, and
       the destination unless the file was opened with the "skip that write-out" switch (SCE_NOWBDC), out of the
       processor's fast copy (its cache), so the second processor works on the latest values. */
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (!(mode & SCE_NOWBDC)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(req, sizeof(FsReadRequest));
    /* Step 5. Send the request. If sending fails, give up. */
    if (sceSifCallRpc(&_cd, FS_READ, 0, &_send_data, sizeof(FsReadRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 6. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 7. No-wait file: return at once. (The same test as step 4.)
       match: (for programmers) the (short) makes the compiler test the mode again instead of reusing step 4's
       answer, as the original does. */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    /* Step 8. Otherwise sleep until the answer arrives and return the count. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Sends a special command (one only that kind of device knows) to an open file, with one block of data going in and
   another coming back.
   In: `fd`, the file number; `cmd`, the command; `arg`, `arglen`, the data going in; `buf`, `buflen`, where the answer
   goes. Out: the device's answer, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceIoctl2
int sceIoctl2(int fd, int cmd, void *arg, unsigned int arglen, void *buf, unsigned int buflen)  {
    _sceFsIob *io = get_iob(fd);
    FsIoctl2Request *req = (FsIoctl2Request *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_IOCTL2);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. The file must be open, and neither block may be over 1,024 bytes. */
    if (io == 0 || io->mode == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    if (arglen > FS_PATH_MAX || buflen > FS_PATH_MAX) {
        _sceFsSigSema();
        return SCE_EINVAL;
    }
    /* Step 3. Build the request: the data going in, the file, the command, where the answer goes. */
    /* No data: the length is cleared here, then set from `arglen` below either way. */
    if (arg == 0) {
        req->arglen = 0;
    } else {
        memcpy(req->arg, arg, arglen);
    }
    req->fd = io->fd;
    req->cmd = cmd;
    req->arglen = arglen;
    /* Step 4. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->buflen = buflen;
    req->result = &result;
    req->resultSize = 4;
    req->buf = buf;
    req->sema = sema;
    /* Step 5. Send the request. If sending fails, give up. */
    sceSifWriteBackDCache(&_send_data, sizeof(FsIoctl2Request));
    if (sceSifCallRpc(&_cd, FS_IOCTL2, 0, &_send_data, sizeof(FsIoctl2Request), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 6. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 7. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Sends a file request that needs only a name, and waits for the answer. Deleting a file, removing a folder, opening a
   folder, changing folder and detaching a device all go through here.
   In: `name`; `cmd`, which request. Out: the answer, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c _sceCallCode
int _sceCallCode(const char *name, int cmd)  {
    FsPathRequest *req = (FsPathRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(cmd);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the name into the request, cut to 1,024 characters. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
        i = FS_PATH_MAX - 1;
    }
    /* Step 3. Make a lock for the answer and note where the answer should go. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 4. Send the request. If sending fails, give up. */
    /* i + 13 bytes: the three four-byte numbers before the name, the name, and its end mark. */
    if (sceSifCallRpc(&_cd, cmd, 0, &_send_data, i + 13, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 5. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 6. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Deletes a file. In: `name`. Out: 0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceRemove
int sceRemove(const char *name)  {
    return _sceCallCode(name, FS_REMOVE);
}

/* Makes a folder. In: `name`; `mode`, who may use it. Out: 0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceMkdir
int sceMkdir(const char *name, int mode)  {
    FsMkdirRequest *req = (FsMkdirRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_MKDIR);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the name into the request, cut to 1,024 characters, and add the mode. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
        i = FS_PATH_MAX - 1;
    }
    req->mode = mode;
    /* Step 3. Make a lock for the answer and note where the answer should go. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 4. Send the request. If sending fails, give up. */
    /* i + 17 bytes: the four four-byte numbers before the name, the name, and its end mark. */
    if (sceSifCallRpc(&_cd, FS_MKDIR, 0, &_send_data, i + 17, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 5. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 6. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Removes an empty folder. In: `name`. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in filestub_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceRmdir
int sceRmdir(const char *name)  {
    return _sceCallCode(name, FS_RMDIR);
}

/* Formats a storage device, wiping it and laying down an empty file system. The network settings screens use it for
   the hard disk.
   In: `device`, the file system's name; `blockdev`, the part of the disk it lives on (may be left out);
   `arg`, `arglen`, options. Out: 0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceFormat
int sceFormat(const char *device, const char *blockdev, const void *arg, int arglen)  {
    FsFormatRequest *req = (FsFormatRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_FORMAT);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the device name into the request, cut to 1,024 characters. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->device[i] = device[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->device[FS_PATH_MAX - 1] = 0;
    }
    /* Step 3. Copy the disk area's name the same way, or leave it empty. */
    if (blockdev == 0) {
        req->path[0] = 0;
    } else {
        for (i = 0; i < FS_PATH_MAX; i++) {
            if ((req->path[i] = blockdev[i]) == 0) {
                break;
            }
        }
        if (i == FS_PATH_MAX) {
            req->path[FS_PATH_MAX - 1] = 0;
        }
    }
    /* Step 4. Refuse options longer than 1,024 bytes; otherwise copy them in. */
    if (arglen > FS_PATH_MAX) {
        _sceFsSigSema();
        return SCE_E2BIG;
    }
    for (i = 0; i < arglen; i++) {
        req->arg[i] = ((const unsigned char *)arg)[i];
    }
    req->arglen = arglen;
    /* Step 5. Make a lock for the answer and note where the answer should go. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 6. Send the request. If sending fails, give up. */
    sceSifWriteBackDCache(&_send_data, sizeof(FsFormatRequest));
    if (sceSifCallRpc(&_cd, FS_FORMAT, 0, &_send_data, sizeof(FsFormatRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 7. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 8. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Adds a device driver (the code that runs one kind of device, such as the hard disk) to the second processor's file
   system (the part that keeps files and folders). In: `device`, the driver's record. Out: the answer,
   or -1 when the request could not be sent.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceAddDrv
int sceAddDrv(void *device)  {
    FsAddDrvRequest *req = (FsAddDrvRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_ADDDRV);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Build the request and make a lock for the answer. */
    req->device = device;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    /* Step 3. Send the request. If sending fails, give up. */
    if (sceSifCallRpc(&_cd, FS_ADDDRV, 0, req, sizeof(FsAddDrvRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -1;
    }
    /* Step 4. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return -1;
    }
    /* Step 5. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Removes a device driver from the file system. In: `name`. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in filestub_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceDelDrv
int sceDelDrv(const char *name)  {
    return _sceCallCode(name, FS_DELDRV);
}

/* Opens a folder so its entries can be read one at a time with sceDread. In: `name`. Out: a number from 0 to 31 for
   sceDread and sceDclose, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceDopen
int sceDopen(const char *name)  {
    _sceFsIob *io;
    int fd;
    /* Step 1. Start the library on first use. */
    _sceFsWaitS(FS_DOPEN);
    if (_fs_init == 0) {
        sceFsInit();
    }
    _sceFsSigSema();
    /* Step 2. Take a free open-file record. None free: give up (SCE_ENODEV, error -19). */
    io = new_iob();
    if (io == 0) {
        return SCE_ENODEV;
    }
    /* Step 3. Ask the second processor to open the folder. On failure free the record and pass the error on. */
    fd = _sceCallCode(name, FS_DOPEN);
    if (fd < 0) {
        WaitSema(_fs_iob_semid);
        io->mode = 0;
        SignalSema(_fs_iob_semid);
        return fd;
    }
    /* Step 4. Store the other side's number in the record and return the record's number. */
    WaitSema(_fs_iob_semid);
    io->fd = fd;
    fd = io - _iob;
    SignalSema(_fs_iob_semid);
    return fd;
}

/* Closes a folder opened with sceDopen and frees its record. In: `fd`, the folder's number. Out: 0, or a negative
   error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceDclose
int sceDclose(int fd)  {
    FsOpenRequest *req = &_send_data.open;
    _sceFsIob *io;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    /* Step 1. Find the record and take the library's lock. The library must be started and the folder open. */
    io = get_iob(fd);
    _sceFsWaitS(FS_DCLOSE);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || io->mode == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    /* Step 2. Build the request and make a lock for the answer. */
    req->fd = io->fd;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    /* Step 3. Send the request. If sending fails, give up. */
    /* 20 bytes: the request's first five four-byte numbers. */
    if (sceSifCallRpc(&_cd, FS_DCLOSE, 0, req, 20, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 4. Free the record. Then check the second processor took the request. */
    io->mode = 0;
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 5. Sleep until the answer arrives and pass on any error. */
    WaitSema(sema);
    DeleteSema(sema);
    if (result < 0) {
        return result;
    }
    return 0;
}

/* Reads the next entry from an open folder: one file's name, size and dates. Called in a loop to list a folder.
   In: `fd`, the folder's number; `buf`, where to put the entry. Out: above 0 when an entry was read, 0 at the end of
   the folder, a negative error number on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceDread
int sceDread(int fd, void *buf)  {
    FsDreadRequest *req = (FsDreadRequest *)&_send_data;
    _sceFsIob *io;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    /* Step 1. Find the record and take the library's lock. The library must be started and the folder open. */
    io = get_iob(fd);
    _sceFsWaitS(FS_DREAD);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || io->mode == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    /* Step 2. Build the request and make a lock for the answer. */
    req->fd = io->fd;
    req->buf = buf;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    /* Sony's send size covers more than the request; fileio reads only fd and buf. */
    /* Step 3. Send the request. If sending fails, give up.
       @bug: on a failed send it waits on the answer lock (WaitSema) where it should delete it. Nothing will ever
       free that lock, so the game hangs here for good. */
    if (sceSifCallRpc(&_cd, FS_DREAD, 0, req, 32, _rcv_data_rpc, 4, 0, 0) < 0) {
        WaitSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 4. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 5. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Gets a file's details (size, dates, kind) by name, without opening it. In: `name`; `stat`, where to put them. Out:
   0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceGetstat
int sceGetstat(const char *name, void *stat)  {
    FsGetstatRequest *req = (FsGetstatRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_GETSTAT);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the name into the request, cut to 1,024 characters, and note where the details go. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
        i = FS_PATH_MAX - 1;
    }
    req->stat = stat;
    /* Step 3. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 4. Send the request. If sending fails, give up. */
    /* i + 17 bytes: the four four-byte numbers before the name, the name, and its end mark. */
    if (sceSifCallRpc(&_cd, FS_GETSTAT, 0, &_send_data, i + 17, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 5. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 6. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Changes some of a file's details, such as its dates or who may use it. In: `name`; `stat`, the new details; `mask`,
   which of them to change, one bit for each. Out: 0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceChstat
int sceChstat(const char *name, const FsStatBlock *stat, unsigned int mask)  {
    FsChstatRequest *req = (FsChstatRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_CHSTAT);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the name into the request, cut to 1,024 characters, and add the details and the mask. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
        i = FS_PATH_MAX - 1;
    }
    req->stat = *stat;
    req->mask = mask;
    /* Step 3. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 4. Write the request out of the processor's fast copy and send it. If sending fails, give up. */
    sceSifWriteBackDCache(&_send_data, sizeof(FsChstatRequest));
    /* i + 81 bytes: four four-byte numbers, the 64-byte details, the name, and its end mark. */
    if (sceSifCallRpc(&_cd, FS_CHSTAT, 0, &_send_data, i + 81, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 5. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 6. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Renames or moves a file. In: `from`, the old name; `to`, the new one. Out: 0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceRename
int sceRename(const char *from, const char *to)  {
    FsRenameRequest *req = (FsRenameRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_RENAME);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy both names into the request, each cut to 1,024 characters. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->from[i] = from[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->from[FS_PATH_MAX - 1] = 0;
    }
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->to[i] = to[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->to[FS_PATH_MAX - 1] = 0;
    }
    /* Step 3. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 4. Write the request out of the processor's fast copy and send it. If sending fails, give up. */
    sceSifWriteBackDCache(&_send_data, sizeof(FsRenameRequest));
    if (sceSifCallRpc(&_cd, FS_RENAME, 0, &_send_data, sizeof(FsRenameRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 5. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 6. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Changes the folder that names without a full path are looked up in. In: `name`. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in filestub_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceChdir
int sceChdir(const char *name)  {
    return _sceCallCode(name, FS_CHDIR);
}

/* Makes a device write out everything it is still holding in memory, so nothing is lost if the power goes. In:
   `device`, its name; `flag`, options. Out: 0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceSync
int sceSync(const char *device, int flag)  {
    FsOpenRequest *req = &_send_data.open;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_SYNC);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the device name into the request, cut to 1,024 characters, and add the options. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = device[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    req->mode = flag;
    /* Step 3. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 4. Send the request. If sending fails, give up. */
    if (sceSifCallRpc(&_cd, FS_SYNC, 0, &_send_data, sizeof(FsOpenRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 5. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 6. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Attaches a storage device under a name, so its files can be opened. The network settings screens use it for the hard
   disk.
   In: `device`, the name to attach it under; `blockdev`, the part of the disk; `flag`, read-only or not;
   `arg`, `arglen`, options. Out: 0, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceMount
int sceMount(const char *device, const char *blockdev, int flag, const void *arg, int arglen)  {
    FsMountRequest *req = (FsMountRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_MOUNT);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy both names into the request, each cut to 1,024 characters. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->device[i] = device[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->device[FS_PATH_MAX - 1] = 0;
    }
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->path[i] = blockdev[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->path[FS_PATH_MAX - 1] = 0;
    }
    /* Step 3. Refuse options longer than 1,024 bytes; otherwise copy them in with the flag. */
    if (arglen > FS_PATH_MAX) {
        _sceFsSigSema();
        return SCE_E2BIG;
    }
    for (i = 0; i < arglen; i++) {
        req->arg[i] = ((const unsigned char *)arg)[i];
    }
    req->arglen = arglen;
    req->flag = flag;
    /* Step 4. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 5. Write the request out of the processor's fast copy and send it. If sending fails, give up. */
    sceSifWriteBackDCache(&_send_data, sizeof(FsMountRequest));
    if (sceSifCallRpc(&_cd, FS_MOUNT, 0, &_send_data, sizeof(FsMountRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 6. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 7. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Detaches a storage device attached with sceMount. In: `device`, its name. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in filestub_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceUmount
int sceUmount(const char *device)  {
    return _sceCallCode(device, FS_UMOUNT);
}

/* Sends a special command to a device by name, without opening a file on it. Example: asking the hard disk how much
   room is free.
   In: `name`, the device; `cmd`, the command; `arg`, `arglen`, data going in; `buf`, `buflen`, where the answer goes.
   Out: the device's answer, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceDevctl
int sceDevctl(const char *name, int cmd, const void *arg, unsigned int arglen, void *buf, unsigned int buflen)  {
    FsDevctlRequest *req = (FsDevctlRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    _sceFsWaitS(FS_DEVCTL);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the device name into the request, cut to 1,024 characters. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    /* Step 3. Neither block may be over 1,024 bytes. Copy the data going in. */
    if (arglen > FS_PATH_MAX || buflen > FS_PATH_MAX) {
        _sceFsSigSema();
        return SCE_EINVAL;
    }
    for (i = 0; i < arglen; i++) {
        req->arg[i] = ((const unsigned char *)arg)[i];
    }
    req->arglen = arglen;
    req->cmd = cmd;
    /* Step 4. Make a lock for the answer and note where the answer goes. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    req->buf = buf;
    req->buflen = buflen;
    /* Step 5. Write the request out of the processor's fast copy and send it. If sending fails, give up. */
    sceSifWriteBackDCache(&_send_data, sizeof(FsDevctlRequest));
    if (sceSifCallRpc(&_cd, FS_DEVCTL, 0, &_send_data, sizeof(FsDevctlRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 6. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 7. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Makes a second name ("link") that leads to an existing file. In: `existing`, the file; `newname`, the link. Out: 0,
   or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceSymlink
int sceSymlink(const char *existing, const char *newname)  {
    FsRenameRequest *req = (FsRenameRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    /* (The number given to the lock is not used; this copy passes FS_RENAME.) */
    _sceFsWaitS(FS_RENAME);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy both names into the request, each cut to 1,024 characters. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->from[i] = existing[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->from[FS_PATH_MAX - 1] = 0;
    }
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->to[i] = newname[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->to[FS_PATH_MAX - 1] = 0;
    }
    /* Step 3. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 4. Send the request. If sending fails, give up. */
    if (sceSifCallRpc(&_cd, FS_SYMLINK, 0, &_send_data, sizeof(FsRenameRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 5. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 6. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

/* Reads where a link (a second name for a file) leads. In: `name`, the link; `buf`, `buflen`, where to put the real
   name and how much room there is. Out: the answer, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceReadlink
int sceReadlink(const char *name, void *buf, unsigned int buflen)  {
    FsReadlinkRequest *req = (FsReadlinkRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* Step 1. Take the library's lock and start the library on first use. */
    /* (The number given to the lock is not used; this copy passes FS_RENAME.) */
    _sceFsWaitS(FS_RENAME);
    if (_fs_init == 0) {
        sceFsInit();
    }
    /* Step 2. Copy the name into the request, cut to 1,024 characters. */
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    /* Step 3. Note where the answer goes; the room is capped at 1,023 characters. */
    if (buflen >= FS_PATH_MAX) {
        buflen = FS_PATH_MAX - 1;
    }
    req->buf = buf;
    req->buflen = buflen;
    /* Write the answer room out of the processor's fast copy, so old copied bytes do not land over the answer. */
    sceSifWriteBackDCache(buf, buflen);
    /* Step 4. Make a lock for the answer. */
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    /* Step 5. Send the request. If sending fails, give up. */
    if (sceSifCallRpc(&_cd, FS_READLINK, 0, &_send_data, sizeof(FsRenameRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    /* Step 6. Check the second processor took the request. */
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* Step 7. Sleep until the answer arrives and return it. */
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
