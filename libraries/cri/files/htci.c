// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > htci.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/htci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#ifdef VERSION_F2   /* File 2's names for these */
#define htci_err_func htg_ci_err_func
#define htci_files htg_ci_obj
#define htci_lock htci_execserver_enter_flg
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define htci_err_obj htg_ci_err_obj
#endif
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/cri_srd.h"
#include "cri/htci.h"
#include "cri/adxmsg.h"

typedef struct HtCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    signed char rsv;        /* 0x03 */
    long long size;         /* 0x08 */
    int nsct;               /* 0x10 */
    int end_fg;             /* 0x14 */
    int fd;                 /* 0x18 */
    int pos;                /* 0x1c */
    char *buf;              /* 0x20 */
    int req;                /* 0x24 */
    int done;               /* 0x28 */
    SrdObj *stm;            /* 0x2c */
} HtCiFile;

typedef struct HtCiFileLoc {
    int fd;
    int size;
} HtCiFileLoc;

typedef struct HtCiTable {
    int files;
    unsigned int nfiles;
    int nent;
    int namelen;
} HtCiTable;

void htCiExecServer(void);

void htCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context);

int htCiGetFileSize(const char *fname);

int htCiSeek(HtCiFile *h, int offset, int origin);

int htCiTell(HtCiFile *h);

int htCiReqRd(HtCiFile *h, int nsct, char *buf);

int htCiGetStat(HtCiFile *h);

int htCiGetSctLen(void);

int htCiGetNumTr(HtCiFile *h);

int htCiIsExistFile(const char *name);

int htCiOptFn1(void *obj, int code);

extern char *volatile htci_build;

extern void (*htci_err_func)(void *context, const char *message, void *detail);

extern void *htci_err_obj;

extern int htci_lock;

extern CvFsVtbl htci_vtbl;

HtCiFile htci_files[13] = {0};

char htci_path[304] = {0};

HtCiTable htci_dir_table = {0};

int htci_open_mode = 0x8001;

extern char htci_root_dir[264];

extern char htci_prefix[40];

long htCiGetFileSize64(const char *fname);

int htCiGetStat(HtCiFile *h);

void htci_conv_fname(const char *name, char *out);

int htci_analysis_flist(char *buf, char *list, int n, int nameLen);

void htci_init_flist(void);

void htci_get_finf(const char *name, HtCiFileLoc *loc);

/* Says whether file positions on the developer's computer are 64-bit, by asking the disc reader.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetFileSystem64
int htCiGetFileSystem64(void)  {
    return SRD_GetFilesystem64();
}

/* Passes on the setting for whether calls to the developer's computer hold the device lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiSetLockHost
void htCiSetLockHost(int sw)  {
    SRD_SetLockHost(sw);
}

/* Says whether calls to the developer's computer hold the device lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetLockHost
int htCiGetLockHost(void)  {
    return SRD_GetLockHost();
}

/* Gives the developer's-computer file device's table of file functions, for adding it to the file layer. It also puts
   the device's starting folder and name back to their defaults.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetInterface
CvFsVtbl *htCiGetInterface(void)  {
    htci_build;
    htCiSetRootDir(0);
    htCiSetAccessName(0);
    return &htci_vtbl;
}

/* Waits a very short while by counting.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_wait
void htci_wait(void)  {
    int count;
    /* match: GCC deletes this empty loop when the test is `count >= 0` */
    for (count = 0x1FFF; count > -1; count -= 32) {
    }
}

/* Hands an error message from the developer's-computer file device to the registered error function, if there is one.
   Games: Both games; File 2 also has its own copy in htci_call_errfn_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_call_errfn
void htci_call_errfn(void *detail, const char *message)  {
    if (htci_err_func != 0) {
        htci_err_func(htci_err_obj, message, detail);
    }
}

/* Says whether any open file on the developer's computer is being read right now. Out: 1 when one is.
   Games: Both games; File 2 also has its own copy in 00334038_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_is_exec_hn
int htci_is_exec_hn(void)  {
    int i;
    for (i = 0; i < 13; i++) {
        if (htci_files[i].used == 1 && htci_files[i].state == 2) {
            return 1;
        }
    }
    return 0;
}

/* Asks whether the read on one file on the developer's computer is still going on. Out: 1 while it is; 0 when it has
   ended or the question failed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_is_exec_hn_one
int htci_is_exec_hn_one(HtCiFile *h)  {
    int result;
    int ret;
    SRD_SetHistory(0x4000);
    result = SRD_SceIoctl(h->fd, 1, &h->end_fg);
    SRD_SetHistory(0x4001);
    ret = 0;
    if (result >= 0) {
        ret = h->end_fg != 1;
    }
    return ret;
}

/* When a read reaches past the end of a file on the developer's computer, fills the part of the memory beyond the
   file's end with zeros, so no stale data is left there. A block is 2,048 bytes (<< 11 is times 2,048). In: `h`, the
   file; `nsct`, not used: the code takes the count of blocks asked for from h->req.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_zero_padding
void htci_zero_padding(HtCiFile *h, int nsct)  {
    unsigned long long end;
    int n;
    end = ((unsigned long long)h->pos + h->req) << 11;
    if (h->size < end) {
        n = end - h->size;
        memset(h->buf + (h->req << 11) - n, 0, n);
    }
}

void htCiExecHndl(HtCiFile *h);

/* Does one round of work for an open file on the developer's computer: looks at how its read is getting on and updates
   the file's state. In: `h`, the file.
   Games: Both games.
   Versions: Japanese. */
void htCiExecHndl(HtCiFile *h)  {
    if (h->stm == NULL) {
        return;
    }
    SVM_LockVar();
    switch (SRD_GetStat(h->stm)) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    /* The read failed: the file is marked failed and the read request given back. */
    case 9:
        h->state = 3;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    /* The read finished: the blocks count as read, the position moves on, and the request is given back. */
    case 3:
        h->done = h->req;
        h->state = 1;
        h->pos += h->req;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    /* The read was dropped: the file is idle again. */
    case 0:
        h->state = 0;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    }
    SVM_UnlockVar();
}

/* Does one round of work for every open file on the developer's computer (the "host" device, used in development in
   place of the disc). If it is called again while a round is running, the second call does nothing.
   Games: Both games; File 2 also has its own copy in 00323a00_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiExecServer
void htCiExecServer(void)  {
    int i;
    if (SVM_TestAndSet(&htci_lock) != 0) {
        for (i = 0; i < 13; i++) {
            if (htci_files[i].used == 1) {
                htCiExecHndl(&htci_files[i]);
            }
        }
        htci_lock = 0;
    }
}

/* Registers the function the developer's-computer file device reports errors to, and a value handed to it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiEntryErrFunc
void htCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context)  {
    htci_err_func = callback;
    htci_err_obj = context;
}

/* Says whether a file exists on the developer's computer. The device's table of known files is asked first; failing
   that, it tries to open the file. Out: 1 when it exists, 0 when not or no name is given.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiIsExistFile
int htCiIsExistFile(const char *name)  {
    HtCiFileLoc loc;
    int fd;
    if (name == 0) {
        return 0;
    }
    htci_get_finf(name, &loc);
    if (loc.size == 0) {
        htci_conv_fname(name, htci_path);
        SRD_SetHistory(0x4200);
        fd = SRD_SceOpen(htci_path, 1);
        SRD_SetHistory(0x4201);
        if (fd < 0) {
            return 0;
        }
        SRD_SetHistory(0x4300);
        SRD_SceClose(fd);
        SRD_SetHistory(0x4301);
    }
    return 1;
}

/* Gives the size of a file on the developer's computer (the low 32 bits of the 64-bit size).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetFileSize
int htCiGetFileSize(const char *fname)  {
    return htCiGetFileSize64(fname);
}

long htCiGetFileSize64(const char *fname);

/* Finds the size of an open file on the developer's computer: it moves to the file's start, then to its end, and the
   place reached is the size. SRD_SceLseek's last value says what a move counts from: 0 the start, 2 the end. The
   SRD_SetHistory numbers mark each step for a developer chasing a stuck read. In: `fd`, the file number. Out: the size,
   0 on failure.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_get_fsize_opened
long htci_get_fsize_opened(int fd)  {
    long result;
    SRD_SetHistory(0x4700);
    result = SRD_SceLseek(fd, 0, 0);
    SRD_SetHistory(0x4701);
    if (result < 0) {
        return 0;
    }
    SRD_SetHistory(0x4800);
    result = SRD_SceLseek(fd, 0, 2);
    SRD_SetHistory(0x4801);
    if (result < 0) {
        return 0;
    }
    return result;
}

/* Finds a free record for an open file on the developer's computer. Out: the record, or 0 when all 13 are in use.
   Games: Both games; File 2 also has its own copy in htci_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_alloc
HtCiFile *htci_alloc(void)  {
    HtCiFile *found = 0;
    int i;
    for (i = 0; i < 13; i++) {
        if (htci_files[i].used == 0) {
            found = &htci_files[i];
        }
    }
    return found;
}

// src: DW4 src/cri/htci.c htci_free
extern char D_0021ED18[];
extern int htg_ci_dbg_out_lv;
void htCiStopTr(HtCiFile *h);
void htci_free(HtCiFile *h);

/* Closes a file on the developer's computer: stops a read still going on, closes the file (unless it came from the
   table of known files, which keeps its files open), and frees the record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiClose
void htCiClose(HtCiFile *h) {
    int result;

    if (h != 0) {
        if ((unsigned char)h->state >= 2) {
            htCiStopTr(h);
        }
        if (h->cached == 0) {
            SRD_SetHistory(0x5000);
            result = SRD_SceClose(h->fd);
            SRD_SetHistory(0x5001);
            if (result < 0 && htg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021ED18);
            }
        }
        h->used = 0;
        htci_free(h);
    }
}

/* Clears an open file's record on the developer's-computer device, which frees it.
   Games: Both games.
   Versions: Japanese. */
void htci_free(HtCiFile *h)  {
    memset(h, 0, sizeof(HtCiFile));
}

extern char D_0021ED30[];

/* Moves the read position of a file on the developer's computer, counted in 2,048-byte blocks. In: `h`, the file;
   `offset`; `origin`, what the offset counts from: 0 the start, 1 the present position, 2 the end. Out: the new
   position, kept within the file; 0 without a record (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiSeek
int htCiSeek(HtCiFile *h, int offset, int origin)  {
    int position;
    if (h == 0) {
        htci_call_errfn(h, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    if (origin == 0) {
        h->pos = offset;
    } else if (origin == 2) {
        h->pos = h->nsct + offset;
    } else if (origin == 1) {
        h->pos += offset;
    }
    position = h->pos;
    h->done = 0;
    if (position >= h->nsct) {
        position = h->nsct;
    }
    if (position < 0) {
        position = 0;
    }
    h->pos = position;
    return position;
}

extern char D_0021ED30[];

/* Gives the read position, in blocks, of a file on the developer's computer; 0 without a record (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiTell
int htCiTell(HtCiFile *h)  {
    if (h == 0) {
        htci_call_errfn(0, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    return h->pos;
}

extern char D_0021ED30[];

extern char D_0021ED48[];

extern char D_0021ED68[];

/* Starts reading blocks from a file on the developer's computer. In: `h`, the file; `nsct`, how many blocks; `buf`,
   where to put them. Out: how many blocks will be read (fewer at the end of the file); 0 when nothing was started.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiReqRd
int htCiReqRd(HtCiFile *h, int nsct, char *buf)  {
    unsigned long nbyte;
    /* Step 1. Check the record, the count and the memory. Only one read at a time is allowed on this device. */
    if (h == 0) {
        htci_call_errfn(h, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    if (nsct < 0) {
        htci_call_errfn(h, D_0021ED48 /* "E0092713:nsct < 0.(htCiReqRd)" */);
        return 0;
    }
    if (buf == 0) {
        htci_call_errfn(h, D_0021ED68 /* "E0092714:buf is null.(htCiReqRd)" */);
        return 0;
    }
    if (htci_is_exec_hn() == 1) {
        return 0;
    }
    if (h->state == 2) {
        return 0;
    }
    /* Asking for no blocks counts as finished at once. */
    if (nsct == 0) {
        h->state = 1;
        return 0;
    }
    /* Step 2. Take the disc reader's request record. */
    h->stm = SRD_Create();
    if (h->stm == 0) {
        return 0;
    }
    /* Step 3. Work out the count, cut down to what is left of the file, and zero the memory past the file's end. */
    h->buf = buf;
    h->req = (nsct < h->nsct - h->pos) ? nsct : h->nsct - h->pos;
    nbyte = nsct << 11;
    if (h->size < nbyte) {
        nbyte = h->size;
    }
    htci_zero_padding(h, h->req);
    /* Step 4. Hand the request to the reader. */
    if (SRD_ReqRdHst(h->stm, h->fd, h->pos, nbyte, buf) == 0) {
        return 0;
    }
    /* Step 5. In "wait" mode, run the read to its end here and move the position on. Otherwise mark the file as
       reading. */
    if (htci_open_mode == 1) {
        SRD_WaitForExecServer();
        SRD_ExecServer();
        h->pos += h->req;
        SRD_Destroy(h->stm);
        h->stm = 0;
        h->state = 1;
        h->done = h->req;
    } else {
        h->state = 2;
        h->done = 0;
    }
    h->end_fg = 0;
    return h->req;
}

extern char D_0021ED30[];

/* Gives the state of a read on a file on the developer's computer. A missing file record is reported as an error and
   counts as idle.
   Games: Both games; File 2 also has its own copy in dvCiGetStat_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetStat
int htCiGetStat(HtCiFile *h)  {
    if (h == 0) {
        htci_call_errfn(0, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    return h->state;
}

/* Gives the block size used for files on the developer's computer: always 2,048 bytes, as on the disc.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetSctLen
int htCiGetSctLen(void)  {
    return 0x800;
}

extern char D_0021ED30[];

/* Says how many bytes the last read on a file on the developer's computer brought, once it has finished; 0 in any
   other state.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetNumTr
int htCiGetNumTr(HtCiFile *h)  {
    if (h == 0) {
        htci_call_errfn(0, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    if (h->state == 1) {
        return h->done << 11;
    }
    return 0;
}

/* Gives the 64-bit size of a file on the developer's computer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_get_filesize64
long htci_get_filesize64(const char *fname)  {
    return htCiGetFileSize64(fname);
}

/* Gives the upper half of the 64-bit count of bytes a read brought, never more than the file's size.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_getnumtr_upper
int htci_getnumtr_upper(h)
    HtCiFile *h;  {
    unsigned long long size = (long long)h->done << 11;
    return (long long)(h->size < size ? h->size : size) >> 32;
}

/* Gives the lower half of the 64-bit count of bytes a read brought, never more than the file's size.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_getnumtr_lower
int htci_getnumtr_lower(h)
    HtCiFile *h;  {
    unsigned long long size = (long long)h->done << 11;
    return (int)((h->size < size ? h->size : size) & 0xFFFFFFFF);
}

/* Gives the upper half of a file's 64-bit size on the developer's computer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_filesize_upper
int htci_filesize_upper(fname)
    const char *fname;  {
    return htci_get_filesize64(fname) >> 0x20;
}

/* Gives the lower half of a file's 64-bit size on the developer's computer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_filesize_lower
int htci_filesize_lower(fname)
    const char *fname;  {
    return (int)(htci_get_filesize64(fname) & 0xFFFFFFFF);
}

/* match: old-style getter definitions called with no arguments; retail never loads a0 before these calls */
/* The "anything else" function of the developer's-computer file device. In: `handl`, the file or path; `arg1`, which
   request: 0xC8 and 0xC9 the halves of the 64-bit byte count, 0xCA to 0xCD the halves of a 64-bit file size, 0x12B "do
   you handle 64-bit sizes" (answer 1). Out: the answer, 0 for an unknown request.
   Games: Both games; File 2 also has its own copy in func_0013B9B0_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiOptFn1
int htCiOptFn1(void *obj, int code)  {
    int result;
    result = 0;
    if (obj == 0) {
        return 0;
    }
    switch (code) {
    case 200:
        result = htci_getnumtr_upper();
        break;
    case 201:
        result = htci_getnumtr_lower();
        break;
    case 202:
    case 204:
        result = htci_filesize_upper();
        break;
    case 203:
    case 205:
        result = htci_filesize_lower();
        break;
    case 299:
        result = 1;
        break;
    }
    return result;
}

/* Says whether a path has a colon among its first 16 characters, which marks a device name in front. Out: 1 when it
   has.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_is_inc_colon
int htci_is_inc_colon(const char *path)  {
    unsigned int len;
    unsigned int i;
    len = strlen(path);
    if (len > 16) {
        len = 16;
    }
    for (i = 0; i < len; i++) {
        if (path[i] == ':') {
            return 1;
        }
    }
    return 0;
}

void htci_conv_fname(const char *name, char *out);

/* Puts one character in the form file names are compared in on this device: a slash for a backslash. Capitals are left
   alone.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_conv_cmp
char htci_conv_cmp(char c)  {
    return ((c ^ 0x5C) != 0) ? c : 0x2F;
}

/* Says whether two characters of a file name count as the same (slash direction aside). Out: 0 when the same, -1 when
   not.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_charicmp
int htci_charicmp(char a, char b)  {
    int ca;
    ca = htci_conv_cmp(a);
    return ((ca ^ htci_conv_cmp(b)) != 0) ? -1 : 0;
}

/* Says whether two file names count as the same (slash direction aside). Out: 0 when the same, -1 when not.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_stricmp
int htci_stricmp(const char *a, const char *b)  {
    int len;
    int i;
    len = strlen(a);
    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (htci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }
    return 0;
}

/* Splits a text of file names, one on each line, into the device's table of known files. In: `buf`, the table's
   memory; `list`, the text; `n`, the most names; `nameLen`, the longest name. Out: how many names were taken.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_analysis_flist
int htci_analysis_flist(char *buf, char *list, int n, int nameLen)  {
    int i;
    int start;
    int count;
    int len;
    char *dst;
    i = 0;
    count = 0;
    start = 0;
    /* For each line: turn backslashes into slashes, trim the line end, and copy the name into the table behind the
       room kept for each file's details. */
    while (list[i] != 0) {
        if (list[i] == '\\') {
            list[i] = '/';
        }
        if (list[i] == '\n' || list[i] == '\r' || list[i] == 0) {
            if (list[i + 1] == '\n' || list[i + 1] == '\r' || list[i + 1] == 0) {
                i++;
            }
            len = i - start;
            if (list[i - 1] == '\n' || list[i - 1] == '\r') {
                list[i - 1] = 0;
            }
            dst = buf + (n * sizeof(HtCiFileLoc) + count * (nameLen + 1));
            memcpy(dst, list + start, len);
            if (dst[len - 1] != 0) {
                dst[len] = 0;
            }
            start = i + 1;
            count++;
            if (count == n) {
                break;
            }
        }
        i++;
    }
    /* Note the table as the one in use, if none was. */
    if (htci_dir_table.files == 0) {
        htci_dir_table.files = (int)buf;
        htci_dir_table.nfiles = count;
        htci_dir_table.nent = n;
        htci_dir_table.namelen = nameLen;
    }
    return count;
}

/* Reads a list-of-files text from the developer's computer into memory, at most its first 4,096 bytes. In: `name`, the
   list file; `buf`, where to put it. Out: 1 when read, 0 when it cannot be opened, measured or read.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_load_flist
int htci_load_flist(const char *name, void *buf)  {
    char path[256];
    int fd;
    long size;
    int ret;
    /* Step 1. Make the full path and open the file. */
    memset(path, 0, 256);
    htci_conv_fname(name, path);
    SRD_SetHistory(0x6000);
    fd = SRD_SceOpen(path, 1);
    SRD_SetHistory(0x6001);
    if (fd < 0) {
        return 0;
    }
    /* Step 2. Find its size by moving to the end, then go back to the start. */
    SRD_SetHistory(0x6100);
    size = SRD_SceLseek(fd, 0, 2);
    SRD_SetHistory(0x6101);
    if (size < 0) {
        return 0;
    }
    SRD_SetHistory(0x6200);
    ret = SRD_SceLseek(fd, 0, 0);
    SRD_SetHistory(0x6201);
    if (ret < 0) {
        return 0;
    }
    /* Step 3. Read up to 4,096 bytes and close the file. */
    if (size > 4096) {
        size = 4096;
    }
    SRD_SetHistory(0x6300);
    ret = SRD_SceRead(fd, buf, size);
    SRD_SetHistory(0x6301);
    if (ret < 0) {
        SRD_SetHistory(0x6500);
        SRD_SceClose(fd);
        SRD_SetHistory(0x6501);
        return 0;
    }
    SRD_SetHistory(0x6400);
    SRD_SceClose(fd);
    SRD_SetHistory(0x6401);
    return 1;
}

extern char htg_rbuf[0x1000];
extern char D_0021EEC8[], D_0021EEF8[], D_0021EF28[], D_0021EF50[];
int close_file_all(void);
int open_file_all(char *buf, int n);

extern char D_0021EDD8[], D_0021EE00[], D_0021EE20[], D_0021EE38[];
extern int htg_ci_dbg_out_lv;

/* Opens the files named in the developer's-computer device's table of known files, up to 13, and stores each one's
   file number (the number later reads name it by) and size in the table, so later opens can skip the slow open. In:
   `buf`, the table; `n`, how many names. Out: how many were opened. Failures are printed on the debug console, a
   developer's screen no player sees. The game runs it only when files come from a developer's computer, not from
   the disc.
   SRD_SetHistory notes a place number before and after each slow call (0x6600 and 0x6601 around the first open, 0x6800
   and 0x6801 around the close, 0x6700 and 0x6701 around the second open), so a developer can see where a stuck read
   stopped.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c open_file_all
int open_file_all(char *buf, int n) {
    HtCiFileLoc *files = (HtCiFileLoc *)buf;
    char path[256];
    char *name;
    int i;
    int fd;
    int opened;
    int failed;

    opened = 0;
    failed = 0;
    memset(path, 0, 256);
    if (n > 13) {
        n = 13;
    }
    /* For each name: make its full path and open it. */
    for (i = 0; i < n; i++) {
        name = (char *)files + (htci_dir_table.nent * 8 + (htci_dir_table.namelen + 1) * i);
        htci_conv_fname(name, path);
        if (name[0] == 0) {
            continue;
        }
        SRD_SetHistory(0x6600);
        fd = SRD_SceOpen(path, 1);
        SRD_SetHistory(0x6601);
        if (fd < 0) {
            if (htg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021EDD8, path);
            }
            failed++;
            continue;
        }
        /* Store the file number and measure the size. Then the file is closed and opened again in the device's working
           mode (htci_open_mode).
           @bug: the second open's file number is thrown away, so the table keeps the number of the file just closed;
           a later read through the table names a closed file. */
        files[i].fd = fd;
        opened++;
        files[i].size = htci_get_fsize_opened(fd);
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EE00, name);
        }
        SRD_SetHistory(0x6800);
        SRD_SceClose(fd);
        SRD_SetHistory(0x6801);
        SRD_SetHistory(0x6700);
        SRD_SceOpen(path, htci_open_mode);
        SRD_SetHistory(0x6701);
    }
    /* Print the totals for developers. */
    if (htg_ci_dbg_out_lv == 0) {
        scePrintf(D_0021EE20, opened);
    }
    if (failed > 0) {
        if (htg_ci_dbg_out_lv != 2) {
            scePrintf(D_0021EE38, 10);   /* "HTCI: Error, Can't load all cache file." and a new line (10) */
        }
    }
    return opened;
}

extern char D_0021EE68[], D_0021EE90[], D_0021EEB0[];

/* Closes every file kept open by the table of known files, and forgets the table. Out: 1, or 0 when there is no table.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. defined above htci_init_flist, as in the game: the compiler treats a call to a function it has
   already compiled differently, and the last print's delay slot shows it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c close_file_all
int close_file_all(void) {
    char path[256];
    HtCiFileLoc *files;
    char *name;
    unsigned int i;
    unsigned int n;
    int closed;
    int ret;

    closed = 0;
    files = (HtCiFileLoc *)htci_dir_table.files;
    if (files == 0) {
        return 0;
    }
    n = htci_dir_table.nfiles;
    for (i = 0; i < n; i++) {
        name = (char *)files + (htci_dir_table.nent * 8 + (htci_dir_table.namelen + 1) * i);
        htci_conv_fname(name, path);
        if (name[0] == 0) {
            continue;
        }
        SRD_SetHistory(0x6900);
        ret = SRD_SceClose(files[i].fd);
        SRD_SetHistory(0x6901);
        if (ret < 0) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EE68, path);
            }
        } else {
            closed++;
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EE90, path);
            }
        }
    }
    if (htg_ci_dbg_out_lv != 2) {
        scePrintf(D_0021EEB0, closed);
    }
    htci_init_flist();
    return 1;
}

/* match: the address sum */
/* Finds a file by name in the table of known files. In: `out`, where to put its file number and size (both 0 when it
   is not there); `name`; `entries`, `n`, the table.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c get_fstate
void get_fstate(HtCiFileLoc *out, const char *name, HtCiFileLoc *entries, int n)  {
    int i;
    for (i = 0; i < n; i++) {
        const char *entryName = (char *)entries + (htci_dir_table.nent * sizeof(HtCiFileLoc) + i * (htci_dir_table.namelen + 1));
        if (htci_stricmp(name, entryName) == 0) {
            out->fd = entries[i].fd;
            out->size = entries[i].size;
            return;
        }
    }
    out->fd = 0;
    out->size = 0;
}

/* Forgets the developer's-computer device's table of known files.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_init_flist
void htci_init_flist(void)  {
    memset(&htci_dir_table, 0, sizeof(HtCiTable));
}

/* Looks a file up in the table of known files, if there is one. In: `name`; `loc`, where to put its file number and
   size (both 0 when unknown).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_get_finf
void htci_get_finf(const char *name, HtCiFileLoc *loc)  {
    loc->fd = 0;
    loc->size = 0;
    if (htci_dir_table.files != 0) {
        get_fstate(loc, name, (HtCiFileLoc *)htci_dir_table.files, htci_dir_table.nfiles);
    }
}

/* Says whether the table of known files has a file. Out: 1 when it has.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiIsExistFcache
int htCiIsExistFcache(const char *name)  {
    HtCiFileLoc loc;
    htci_get_finf(name, &loc);
    return loc.size != 0;
}

/* match: retail tests mode 0 separately before mode 1, which an if/else does not emit. */
/* Sets how files on the developer's computer are opened: mode 1 as given; anything else the device's usual mode
   (0x8001, which lets reads run without waiting).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiSetOpenMode
void htCiSetOpenMode(int mode)  {
    switch (mode) {
    case 0:
        htci_open_mode = 0x8001;
        break;
    case 1:
        htci_open_mode = mode;
        break;
    default:
        htci_open_mode = 0x8001;
        break;
    }
}

void htCiSetRootDir(const char *path);

/* Gives the starting folder put in front of file names on the developer's computer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetRootDir
char *htCiGetRootDir(void)  {
    return htci_root_dir;
}

void htCiSetAccessName(const char *prefix);

/* Gives the device name put in front of file names on the developer's computer, such as "host:".
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetAccessName
char *htCiGetAccessName(void)  {
    return htci_prefix;
}

/* Gives the mode files on the developer's computer are opened in.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_get_opmode
int htci_get_opmode(void)  {
    return htci_open_mode;
}

extern char htci_root_dir[264];

extern char htci_prefix[40];

extern char D_0021ED90[], D_0021EDA8[];
extern int htg_ci_dbg_out_lv;

/* Stops the read in progress on a file on the developer's computer and waits until it has really stopped, giving up
   with a message after a long count. In: `h`, the file. The file is idle afterwards.
   Games: Both games.
   Versions: Japanese. */
void htCiStopTr(HtCiFile *h)  {
    int count = 0;

    if (h == 0) {
        htci_call_errfn(h, D_0021ED90);
        return;
    }
    if ((unsigned char)h->state < 2) {
        return;
    }
    if (h->stm != 0) {
        SRD_Break(h->stm);
    }
    while (1) {
        SRD_ExecServer();
        htCiExecServer();
        htCiGetStat(h);
        if (h->state != 2) {
            break;
        }
        count += 1;
        if (count > 0x63FFF6) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EDA8);
            }
            break;
        }
        htci_wait();
    }
    h->state = 0;
    h->done = 0;
}

/* Loads a list of files on the developer's computer ahead of time and opens them all, so that opening one later is
   instant. In: `flist`, the list file's name; `fcbuf`, `fcsize`, memory for the table; `maxflen`, the longest name.
   Out: the bytes of the table used; 0 when anything is missing or the list cannot be read.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiLoadFcache
int htCiLoadFcache(const char *flist, void *fcbuf, unsigned int fcsize, int maxflen)  {
    int n;
    int found;
    int stride;

    /* Step 1. Close the files of any earlier table. */
    memset(htg_rbuf, 0, sizeof(htg_rbuf));
    if (htci_dir_table.files == 0) {
        htci_init_flist();
    }
    close_file_all();
    /* Step 2. Check the three things needed are there. */
    if (flist == 0) {
        return 0;
    }
    if (fcbuf == 0) {
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EEC8, fcbuf);
        }
        return 0;
    }
    if (fcsize == 0) {
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EEF8, fcsize);
        }
        return 0;
    }
    /* Step 3. Read the list file. */
    memset(fcbuf, 0, fcsize);
    if (htci_load_flist(flist, htg_rbuf) == 0) {
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EF28, flist);
        }
        htci_call_errfn(0, D_0021EF50);
        return 0;
    }
    /* Step 4. Turn its text into table entries and open each file. */
    n = htci_analysis_flist(fcbuf, htg_rbuf, fcsize / (maxflen + 9), maxflen);
    stride = maxflen + 1;
    found = open_file_all(fcbuf, n);
    return fcsize / (maxflen + 9) * 8 + found * stride;
}

extern char D_0021EAD8[], D_0021EB08[], D_0021EB28[], D_0021EB50[]; /* the error messages */
extern char D_0021EB88[], D_0021EBB0[], D_0021EBE8[], D_0021EC18[];
extern int htg_ci_dbg_out_lv;

/* Gives the size of a file on the developer's computer (as a 64-bit number, big enough for files over 4 GB): from the
   table of known files, or by opening the file and moving to its end. In: `fname`. Out: the size; 0 on any failure
   (reported as an error, and printed on the debug console, a developer's screen).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetFileSize64
long htCiGetFileSize64(const char *fname) {
    HtCiFileLoc loc;
    long size;
    int fd;

    if (fname == 0) {
        htci_call_errfn(0, D_0021EAD8);
        return 0;
    }
    /* Step 1. Ask the table. */
    htci_get_finf(fname, &loc);
    /* Step 2. Not known: open the file. Two special results from the open count as failures: 0x10004, "the second
       processor's file module is the wrong version", and 19, "no file numbers left" (the texts printed). */
    if (loc.size == 0) {
        htci_conv_fname(fname, htci_path);
        SRD_SetHistory(0x4400);
        fd = SRD_SceOpen(htci_path, 1);
        SRD_SetHistory(0x4401);
        if (fd < 0) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EB08, htci_path);
            }
            htci_call_errfn(0, D_0021EB28);
            return 0;
        }
        if (fd == 0x10004) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EB50);
            }
            htci_call_errfn(0, D_0021EB88);
            return 0;
        }
        if (fd == 19) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EBB0);
            }
            htci_call_errfn(0, D_0021EB88);
            return 0;
        }
        /* Step 3. Move to the start (SRD_SceLseek counting from 0, the start), then to the end (2, from the end); the
           position there is the size. */
        SRD_SetHistory(0x4600);
        SRD_SceLseek(fd, 0, 0);
        SRD_SetHistory(0x4601);
        SRD_SetHistory(0x4600);
        size = SRD_SceLseek(fd, 0, 2);
        SRD_SetHistory(0x4601);
        if (size < 0) {
            htci_call_errfn(0, D_0021EBE8);
            SRD_SetHistory(0x4500);
            SRD_SceClose(fd);
            SRD_SetHistory(0x4501);
            return 0;
        }
        /* Step 4. Close the file. */
        SRD_SetHistory(0x5000);
        fd = SRD_SceClose(fd);
        SRD_SetHistory(0x5001);
        if (fd < 0) {
            htci_call_errfn(0, D_0021EC18);
            return 0;
        }
    } else {
        size = loc.size;
    }
    return size;
}

extern char D_0021EC48[], D_0021EC70[], D_0021EC98[], D_0021ECC8[], D_0021ECF0[];

/* Opens a file on the developer's computer for reading. A file in the table of known files is already open and is
   simply taken from there. In: `fname`; `rw`, must be 0 (read). Out: the open-file record, or 0 on an error
   (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiOpen
HtCiFile *htCiOpen(const char *fname, void *atr, int rw)  {
    HtCiFileLoc loc;
    HtCiFile *h;

    memset(&loc, 0, sizeof(loc));
    /* Step 1. Check the name and that reading is asked for, and take a free record. */
    if (fname == 0) {
        htci_call_errfn(0, D_0021EC48);
        return 0;
    }
    if (rw != 0) {
        htci_call_errfn(0, D_0021EC70);
        return 0;
    }
    h = htci_alloc();
    if (h == 0) {
        htci_call_errfn(0, D_0021EC98);
        return 0;
    }
    /* Step 2. Ask the table of known files. */
    htci_get_finf(fname, &loc);
    /* Step 3. Not known: find the file's size and open it. */
    if (loc.size == 0) {
        htci_conv_fname(fname, htci_path);
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021ECC8, fname);
        }
        h->size = htCiGetFileSize64(fname);
        if (h->size == 0) {
            return 0;
        }
        SRD_SetHistory(0x4900);
        h->fd = SRD_SceOpen(htci_path, htci_open_mode);
        SRD_SetHistory(0x4901);
        if (h->fd < 0) {
            htci_call_errfn(0, D_0021ECF0);
            htci_free(h);
            return 0;
        }
        h->cached = 0;
    /* Known: use the table's file number and size. */
    } else {
        h->cached = 1;
        h->fd = loc.fd;
        h->size = loc.size;
    }
    /* Step 4. Fill in the record: position at the start, the size in 2,048-byte blocks, nothing being read. */
    h->pos = 0;
    h->buf = 0;
    h->req = 0;
    h->nsct = (h->size + 2047) >> 11;
    h->end_fg = 0;
    h->state = 0;
    h->used = 1;
    return h;
}
