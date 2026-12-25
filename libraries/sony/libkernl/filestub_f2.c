// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > filestub_f2.c */
/* Sony's kernel library (libkernl): file calls that the sound processor carries out.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/filestub.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define __ps2_klibinfo__ D_001F0320
#include "sdk/libkernl/eekernel.h"
#include "sdk/sif.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define FS_MAX_IOB 32
#define FS_PATH_MAX 1024
#define FS_OPEN 0
#define FS_RMDIR 8
#define FS_DELDRV 16
#define FS_CHDIR 18
#define FS_UMOUNT 21
#define UNCACHED_WORD(p) (*(int *)((unsigned int)(p) | 0x20000000))
#define FIRST_VARARG(last, type) (*(type *)((char *)__builtin_next_arg(last) - 6 * 8))
#define SCE_EAGAIN (-11)
#define SCE_ENODEV (-19)
#define SCE_EVERSION (-65540)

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
    char device[FS_PATH_MAX];
    char path[FS_PATH_MAX];
    char arg[FS_PATH_MAX];
    int flag;
    int arglen;
} FsMountRequest;

extern int _fs_init;
extern int _fs_iob_semid;
extern union {
    FsOpenRequest open;
    FsMountRequest mount;
} _send_data;
extern int _rcv_data_rpc[16];
extern _sceFsIob _iob[FS_MAX_IOB];
extern sceSifClientData _cd;
extern char _fsversion[4];
extern char *_fswildcard;

int sceFsInit(void);
_sceFsIob *new_iob(void);
int _sceFsWaitS(int cmd);
void _sceFsSigSema(void);
int _sceCallCode(const char *name, int cmd);

/* Checks that the file service on the second processor is the version this library was built for. Out: 0 when they
   match or either side accepts any version; non-zero when they differ.
   Name: Sony's, from Monster Hunter's symbol list.
   sceOpen runs it before the first file is opened, so the game finds out at once if the disc's file service is the
   wrong one.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c _fs_version
int _fs_version(void) {
    /* The library's version letters sit 12 bytes into a short text the kernel library keeps about itself (its name and
       version). */
    char *expected = &__ps2_klibinfo__[12];
    char *version = _fsversion;
    int result = 0;
    if (memcmp(version, expected, 4) != 0 && memcmp(version, _fswildcard, 4) != 0) {
        result = memcmp(expected, _fswildcard, 4) != 0;
    }
    return result;
}

/* Opens a file or device by name, for example a file on the disc ("cdrom0:...") or on the developer's PC
   ("host0:...").
   In: `name`; `flag`, how to open it (read, write, create, or no-wait: return at once and let the answer come later);
   after it, an optional mode for a new file.
   Out: a file number from 0 to 31 for the other file functions, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   The game opens every disc and hard-disk file with it: loading data files, the hard-disk install, and the developer's
   debug files.
   Games: File 2 only.
   Versions: Japanese. */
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
    /* Step 1. Take the library's lock, start the library on first use, and check the file service's version. */
    _sceFsWaitS(FS_OPEN);
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return SCE_EVERSION;
    }
    /* Step 2. Take a free open-file record. None free: give up. */
    io = new_iob();
    if (io == 0) {
        _sceFsSigSema();
        return SCE_ENODEV;
    }
    /* Step 3. Build the request: the name (cut to the room there is), how to open it, and which record it is for. */
    /* The third input, the file's permission mode, is optional; FIRST_VARARG reads it from where it would be. */
    mode = FIRST_VARARG(flag, int);
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    /* The highest switch of `flag` (the number 0x80000000) is taken off before the request goes to the second
       processor. */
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

/* Removes an empty folder. In: `name`. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceRmdir
int sceRmdir(const char *name) {
    return _sceCallCode(name, FS_RMDIR);
}

/* Removes a device driver (the small program on the second processor that looks after one device) from the file
   system. In: `name`. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceDelDrv
int sceDelDrv(const char *name) {
    return _sceCallCode(name, FS_DELDRV);
}

/* Changes the folder that names without a full path are looked up in. In: `name`. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceChdir
int sceChdir(const char *name) {
    return _sceCallCode(name, FS_CHDIR);
}

/* Detaches a storage device attached with sceMount. In: `device`, its name. Out: 0, or a negative error number.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   The hard-disk code calls it (unmount_pfs0) when it has finished with the game's hard-disk area.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/filestub.c sceUmount
int sceUmount(const char *device) {
    return _sceCallCode(device, FS_UMOUNT);
}
