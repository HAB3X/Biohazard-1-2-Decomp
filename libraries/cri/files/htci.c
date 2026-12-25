// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > htci.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/htci.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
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

/* This file is the "host" file device: it reads files from a developer's computer linked to the console, in place of
   the disc, while the game is being made. Players never use it. Like the disc, it reads in blocks of 2,048 bytes.
   Words used below:
   - a file record: the device's notes on one open file (HtCiFile), up to 13 at once;
   - the table of known files: a list of files opened ahead of time, so later opens are quick;
   - SRD: CRI's disc reader, which does the actual reads (libraries/cri/system/srd.c);
   - SRD_SetHistory(n): leaves a place number before (n ending 00) and after (ending 01) each slow call, so a developer
     can see where a stuck read stopped. The numbers do nothing else;
   - 64-bit: a number big enough for sizes over 4 GB. A 32-bit answer slot holds half of one, so some requests ask for
     the upper or lower half. */

#define HTCI_MAX_FILES 13   /* the most files open at once */
#define HTCI_BLOCK_SHIFT 11 /* x << 11 is x times 2,048: blocks to bytes */

/* What a file record's `state` says about its read. */
#define HTCI_IDLE 0         /* no read */
#define HTCI_DONE 1         /* the last read finished */
#define HTCI_READING 2      /* a read is going on */
#define HTCI_FAILED 3       /* the last read failed */

/* What SRD_GetStat says about a disc reader request (the other answers, 1, 2 and 4 to 8, are steps of a read still
   going on). */
#define SRD_STAT_DROPPED 0
#define SRD_STAT_FINISHED 3
#define SRD_STAT_FAILED 9

/* Sony's numbers for opening and moving in a file (as in include/cri/sifdev_2.h). */
#ifndef SCE_RDONLY
#define SCE_RDONLY 0x0001   /* open for reading */
#endif
#ifndef SCE_NOWAIT
#define SCE_NOWAIT 0x8000   /* reads run on without the caller waiting */
#endif
#ifndef SCE_SEEK_SET
#define SCE_SEEK_SET 0      /* a move counts from the start */
#endif
#ifndef SCE_SEEK_END
#define SCE_SEEK_END 2      /* a move counts from the end */
#endif
#ifndef SCE_FS_EXECUTING
#define SCE_FS_EXECUTING 1  /* the question "is a read still running on this file?" */
#endif

/* htg_ci_dbg_out_lv, how much the device prints on the debug console (a developer's screen no player sees). */
#define HTCI_PRINT_ALL 0    /* print everything */
#define HTCI_PRINT_NONE 2   /* print nothing */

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

/* Says whether the developer's computer handles file sizes over 4 gigabytes, by asking SRD, the disc reader. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetFileSystem64
int htCiGetFileSystem64(void)  {
    return SRD_GetFilesystem64();
}

/* Sets whether reads from the developer's computer lock the disc reader while they run, so no other read can start in
   the middle; `sw` 1 locks. It hands the setting to SRD. The sound library's set-up for the developer's computer
   (ADXPS2_SetupHostFs) calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiSetLockHost
void htCiSetLockHost(int sw)  {
    SRD_SetLockHost(sw);
}

/* Says whether reads from the developer's computer lock the disc reader while they run (1 when they do). No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetLockHost
int htCiGetLockHost(void)  {
    return SRD_GetLockHost();
}

/* Gives the list of this device's functions (open, read, close and so on), which the game hands to CRI's file layer so
   it can read through this device. It also clears the starting folder and the device name ("host:") put in front of
   file names. The sound library's set-up for the developer's computer (ADXPS2_SetupHostFs) passes it to cvFsAddDev.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetInterface
CvFsVtbl *htCiGetInterface(void)  {
    htci_build; /* reads the library's build text, so it is kept in the game */
    htCiSetRootDir(0);
    htCiSetAccessName(0);
    return &htci_vtbl;
}

/* Waits a very short while between two looks at a read that is being stopped, so the console is not asked again at
   once: it counts down 256 times, a few thousand processor steps, well under a thousandth of a second. htCiStopTr calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_wait
void htci_wait(void)  {
    int count;
    /* Count down from 8,191 in steps of 32 (256 steps).
       match: a note for programmers: written `count > -1` because with `count >= 0` the compiler leaves the empty
       loop out. */
    for (count = 0x1FFF; count > -1; count -= 32) {
    }
}

/* Reports an error message of this device to the game's error function (the one htCiEntryErrFunc stored), if the game
   gave one. The host device's functions call it on each error.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_call_errfn
void htci_call_errfn(void *detail, const char *message)  {
    if (htci_err_func != 0) {
        htci_err_func(htci_err_obj, message, detail);
    }
}

/* Says whether any open file on the developer's computer is being read right now. Out: 1 when one is. htCiReqRd asks it
   before it starts a read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_is_exec_hn
int htci_is_exec_hn(void)  {
    int i;
    for (i = 0; i < HTCI_MAX_FILES; i++) {
        if (htci_files[i].used == 1 && htci_files[i].state == HTCI_READING) {
            return 1;
        }
    }
    return 0;
}

/* Asks the console whether a read is still running on one file (request SCE_FS_EXECUTING). The console writes its
   answer in the record's `end_fg`: 1 when the read has ended. Out: 1 when the read is still running (the answer is not
   1); 0 when it has ended or the console could not answer. No code calls it directly.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_is_exec_hn_one
int htci_is_exec_hn_one(HtCiFile *h)  {
    int result;
    int ret;
    SRD_SetHistory(0x4000);
    result = SRD_SceIoctl(h->fd, SCE_FS_EXECUTING, &h->end_fg);
    SRD_SetHistory(0x4001);
    ret = 0;
    if (result >= 0) {
        ret = h->end_fg != 1;
    }
    return ret;
}

/* When a read reaches past the end of a file on the developer's computer, fills the part of the memory beyond the
   file's end with zeros, so no stale data is left there. In: `h`, the file record; `nsct`, the number of blocks, which
   the code does not use: it takes the count from h->req. htCiReqRd calls it when a read runs past the end of the file.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_zero_padding
void htci_zero_padding(HtCiFile *h, int nsct)  {
    unsigned long long end;
    int n;
    /* Where the read ends, in bytes. Past the file's end: zero the bytes beyond it. */
    end = ((unsigned long long)h->pos + h->req) << HTCI_BLOCK_SHIFT;
    if (h->size < end) {
        n = end - h->size;
        memset(h->buf + (h->req << HTCI_BLOCK_SHIFT) - n, 0, n);
    }
}

void htCiExecHndl(HtCiFile *h);

/* Checks how the read on one open file of the developer's computer is getting on and updates the file's state. In: `h`,
   the file record. htCiExecServer runs it for each open file.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void htCiExecHndl(HtCiFile *h)  {
    if (h->stm == NULL) {
        return;
    }
    /* Stop other threads (other running parts of the program) from changing the record meanwhile. */
    SVM_LockVar();
    switch (SRD_GetStat(h->stm)) {
    /* Still going: nothing to do yet. */
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    /* The read failed: mark the file failed and hand the request record back to SRD. */
    case SRD_STAT_FAILED:
        h->state = HTCI_FAILED;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    /* The read finished: the blocks count as read, the position moves on, and the request record goes back. */
    case SRD_STAT_FINISHED:
        h->done = h->req;
        h->state = HTCI_DONE;
        h->pos += h->req;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    /* The read was dropped: the file is idle again. */
    case SRD_STAT_DROPPED:
        h->state = HTCI_IDLE;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    }
    SVM_UnlockVar();
}

/* Does one pass of work for every open file on the developer's computer (the "host" device, used in development in
   place of the disc). If it is called again while a pass is running, the second call does nothing. htCiStopTr calls it
   while it waits for a read to stop.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiExecServer
void htCiExecServer(void)  {
    int i;
    /* SVM_TestAndSet sets the busy mark and says whether it was clear; a pass already running keeps it set. */
    if (SVM_TestAndSet(&htci_lock) != 0) {
        for (i = 0; i < HTCI_MAX_FILES; i++) {
            if (htci_files[i].used == 1) {
                htCiExecHndl(&htci_files[i]);
            }
        }
        htci_lock = 0;
    }
}

/* Stores the game's error function, which this device calls with each error message, and `context`, a value of the
   game's own that the device hands back with each call. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiEntryErrFunc
void htCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context)  {
    htci_err_func = callback;
    htci_err_obj = context;
}

/* Says whether a file exists on the developer's computer. The device's table of known files is asked first; failing
   that, it tries to open the file. Out: 1 when it exists, 0 when not or no name is given. The file layer reaches it
   through the host device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
        /* The marks 0x4200 to 0x4301 in the disc reader's history (a list of recent steps kept for developers) go
           before and after each request to the console. */
        SRD_SetHistory(0x4200);
        fd = SRD_SceOpen(htci_path, SCE_RDONLY);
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

/* Gives the size of a file on the developer's computer, in bytes. Sizes over 4 GB do not fit and come out wrong. The
   file layer reaches it through the host device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetFileSize
int htCiGetFileSize(const char *fname)  {
    return htCiGetFileSize64(fname);
}

long htCiGetFileSize64(const char *fname);

/* Finds the size of an open file on the developer's computer: it moves to the file's start, then to its end, and the
   place reached is the size. In: `fd`, the file number (the console's number for an open file). Out: the size in bytes,
   0 on failure. open_file_all calls it for each file it opens.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_get_fsize_opened
long htci_get_fsize_opened(int fd)  {
    long result;
    /* Move to the start. */
    SRD_SetHistory(0x4700);
    result = SRD_SceLseek(fd, 0, SCE_SEEK_SET);
    SRD_SetHistory(0x4701);
    if (result < 0) {
        return 0;
    }
    /* Move to the end: the place reached is the size. */
    SRD_SetHistory(0x4800);
    result = SRD_SceLseek(fd, 0, SCE_SEEK_END);
    SRD_SetHistory(0x4801);
    if (result < 0) {
        return 0;
    }
    return result;
}

/* Finds a free file record (the device's notes on one open file). Out: the record, or 0 when all 13 are in use. It
   gives the last free one it finds. htCiOpen calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_alloc
HtCiFile *htci_alloc(void)  {
    HtCiFile *found = 0;
    int i;
    for (i = 0; i < HTCI_MAX_FILES; i++) {
        if (htci_files[i].used == 0) {
            found = &htci_files[i];
        }
    }
    return found;
}

extern char D_0021ED18[];
extern int htg_ci_dbg_out_lv;
void htCiStopTr(HtCiFile *h);
void htci_free(HtCiFile *h);

/* Closes a file on the developer's computer: stops a read still going on, closes the file (unless it came from the
   table of known files, which keeps its files open), and frees the file record. A failed close is printed on the debug
   console. The file layer reaches it through the host device's table of functions when the game closes a file.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiClose
void htCiClose(HtCiFile *h) {
    int result;

    if (h != 0) {
        /* Reading or failed: stop the read first. */
        if ((unsigned char)h->state >= HTCI_READING) {
            htCiStopTr(h);
        }
        /* Close the file, unless the table of known files keeps it open. */
        if (h->cached == 0) {
            SRD_SetHistory(0x5000);
            result = SRD_SceClose(h->fd);
            SRD_SetHistory(0x5001);
            if (result < 0 && htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
                scePrintf(D_0021ED18);
            }
        }
        h->used = 0;
        htci_free(h);
    }
}

/* Clears a file record to zeros, which frees it for the next file. htCiClose and htCiOpen call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_free
void htci_free(HtCiFile *h)  {
    memset(h, 0, sizeof(HtCiFile));
}

extern char D_0021ED30[];

/* Moves the read position of a file on the developer's computer, counted in 2,048-byte blocks. In: `h`, the file;
   `offset`, how many blocks to move; `origin`, what the offset counts from: 0 the start, 1 the present position, 2 the
   end. Out: the new position, kept within the file; 0 when there is no record (reported to the game's error function).
   The file layer reaches it through the host device's table of functions.
   Name: from a Capcom game's symbol table (CRI's own name).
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
    /* A move forgets the last read's count. Then keep the position within the file. */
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

/* Gives the read position, in blocks, of a file on the developer's computer; 0 when there is no record (reported to the
   game's error function). The file layer reaches it through the host device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Starts reading blocks from a file on the developer's computer. In: `h`, the file record; `nsct`, how many blocks;
   `buf`, the memory to put them in. Out: how many blocks will be read (fewer at the end of the file); 0 when nothing
   was started. The file layer reaches it through the host device's table of functions each time a file reader asks for
   more data.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    if (h->state == HTCI_READING) {
        return 0;
    }
    /* Asking for no blocks counts as finished at once. */
    if (nsct == 0) {
        h->state = HTCI_DONE;
        return 0;
    }
    /* Step 2. Ask SRD, the disc reader, for a request record (its notes on one read). */
    h->stm = SRD_Create();
    if (h->stm == 0) {
        return 0;
    }
    /* Step 3. Cut the block count down to what is left of the file. The byte count is the blocks asked for, cut down to
       the whole file's size (not to what is left). Zero the memory past the file's end. */
    h->buf = buf;
    h->req = (nsct < h->nsct - h->pos) ? nsct : h->nsct - h->pos;
    nbyte = nsct << HTCI_BLOCK_SHIFT;
    if (h->size < nbyte) {
        nbyte = h->size;
    }
    htci_zero_padding(h, h->req);
    /* Step 4. Hand the request to the reader. */
    if (SRD_ReqRdHst(h->stm, h->fd, h->pos, nbyte, buf) == 0) {
        return 0;
    }
    /* Step 5. In "wait" mode (htCiSetOpenMode(1)), run the read to its end here and move the position on. In the
       usual mode, mark the file as reading; htCiExecHndl finishes it later. */
    if (htci_open_mode == SCE_RDONLY) {
        SRD_WaitForExecServer();
        SRD_ExecServer();
        h->pos += h->req;
        SRD_Destroy(h->stm);
        h->stm = 0;
        h->state = HTCI_DONE;
        h->done = h->req;
    } else {
        h->state = HTCI_READING;
        h->done = 0;
    }
    h->end_fg = 0;
    return h->req;
}

extern char D_0021ED30[];

/* Gives the state of a read on a file on the developer's computer: 0 no read, 1 finished, 2 reading, 3 failed. A
   missing file record is reported to the game's error function and counts as 0. htCiStopTr calls it while it waits for
   a read to stop; the file layer reaches it through the host device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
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

/* Says how many bytes the last read on a file on the developer's computer brought, once it has finished; 0 in any other
   state. The file layer reaches it through the host device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiGetNumTr
int htCiGetNumTr(HtCiFile *h)  {
    if (h == 0) {
        htci_call_errfn(0, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    if (h->state == HTCI_DONE) {
        return h->done << HTCI_BLOCK_SHIFT;
    }
    return 0;
}

/* Gives the size in bytes of a file on the developer's computer, big enough for sizes over 4 gigabytes. Only code not
   yet turned into C calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_get_filesize64
long htci_get_filesize64(const char *fname)  {
    return htCiGetFileSize64(fname);
}

/* Gives the upper part of the count of bytes the last read brought, never more than the file's size. A count over 4
   gigabytes does not fit in one answer, so the file layer asks for the upper part (steps of 4 gigabytes) and the lower
   part in turn, through htCiOptFn1. It is written the way DW4's copy is, with the parameter's type on its own line.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_getnumtr_upper
int htci_getnumtr_upper(h)
    HtCiFile *h;  {
    unsigned long long size = (long long)h->done << HTCI_BLOCK_SHIFT;
    return (long long)(h->size < size ? h->size : size) >> 32;
}

/* Gives the lower half of the count of bytes the last read brought, never more than the file's size (see
   htci_getnumtr_upper). htCiOptFn1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_getnumtr_lower
int htci_getnumtr_lower(h)
    HtCiFile *h;  {
    unsigned long long size = (long long)h->done << HTCI_BLOCK_SHIFT;
    return (int)((h->size < size ? h->size : size) & 0xFFFFFFFF);
}

/* Gives the upper part (steps of 4 gigabytes) of a file's size on the developer's computer. A size over 4 gigabytes
   does not fit in one answer, so the file layer asks for each part in turn, through htCiOptFn1. Written as
   htci_getnumtr_upper is.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_filesize_upper
int htci_filesize_upper(fname)
    const char *fname;  {
    return htci_get_filesize64(fname) >> 0x20;
}

/* Gives the lower half of a file's size on the developer's computer (see htci_filesize_upper). htCiOptFn1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_filesize_lower
int htci_filesize_lower(fname)
    const char *fname;  {
    return (int)(htci_get_filesize64(fname) & 0xFFFFFFFF);
}

/* Answers the file layer's extra questions to this device. In: `obj`, the file record or name; `code`, the question
   (CvFsOptCode in include/cri/cri_cvfs.h): 200 and 201 the upper and lower parts of the bytes the last read brought,
   202 to 205 the upper and lower parts of a file's size, 299 "can you give sizes over 4 gigabytes?" (answer 1). Out:
   the answer, 0 for any other question. The file layer reaches it through the host device's table of functions.
   match: a note for programmers: the helpers are called with nothing passed, as in the game; they find `obj` where this
   function's caller left it. Passing `obj` would change the game's code, so the helpers are written in the older C form
   that allows the call.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy of this function in another file.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiOptFn1
int htCiOptFn1(void *obj, int code)  {
    int result;
    result = 0;
    if (obj == 0) {
        return 0;
    }
    /* The size questions 202/203 and their "Ex" forms 204/205 get the same answer here. */
    switch (code) {
    case CVFS_OPT_NUM_TR64_HIGH:
        result = htci_getnumtr_upper();
        break;
    case CVFS_OPT_NUM_TR64_LOW:
        result = htci_getnumtr_lower();
        break;
    case CVFS_OPT_FILE_SIZE64_HIGH:
    case CVFS_OPT_FILE_SIZE_EX64_HIGH:
        result = htci_filesize_upper();
        break;
    case CVFS_OPT_FILE_SIZE64_LOW:
    case CVFS_OPT_FILE_SIZE_EX64_LOW:
        result = htci_filesize_lower();
        break;
    case CVFS_OPT_FSYS64_INFO:
        result = 1;
        break;
    }
    return result;
}

/* Says whether a path starts with a device name, such as "host:" or "cdrom0:", by looking for a colon among its first
   16 characters. Out: 1 when it has one. htci_conv_fname calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Turns a backslash into a slash, so two file names compare the same whichever slash they use. Other characters,
   capitals too, stay as they are. htci_charicmp calls it for each character.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htci_conv_cmp
char htci_conv_cmp(char c)  {
    return ((c ^ '\\') != 0) ? c : '/';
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

/* Splits a text of file names, one on each line, into the device's table of known files. The table holds first `n`
   pairs of file details (file number and size, 8 bytes each), then `n` name slots of `nameLen` + 1 bytes. In: `buf`,
   the table's memory; `list`, the text; `n`, the most names; `nameLen`, the longest name. Out: how many names were
   taken. htCiLoadFcache calls it.
   Name: from Digimon World 4's decomp.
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
    /* For each character: turn backslashes into slashes. At a line end, copy the line's name into its slot. */
    while (list[i] != 0) {
        if (list[i] == '\\') {
            list[i] = '/';
        }
        if (list[i] == '\n' || list[i] == '\r' || list[i] == 0) {
            /* A two-character line end (carriage return and new line): step over the second one too. */
            if (list[i + 1] == '\n' || list[i + 1] == '\r' || list[i + 1] == 0) {
                i++;
            }
            /* The name runs from the line's start to here; end it where the line end was. */
            len = i - start;
            if (list[i - 1] == '\n' || list[i - 1] == '\r') {
                list[i - 1] = 0;
            }
            /* The name slots come after the n file details. */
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
   list file; `buf`, where to put it. Out: 1 when read, 0 when it cannot be opened, measured or read. The numbers 0x6000
   to 0x6501 it notes in the disc reader's history (SRD_SetHistory, a list of recent steps kept for developers) mark
   each step. htCiLoadFcache calls it, and the disc device's load_flist for a list named "HST:".
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    fd = SRD_SceOpen(path, SCE_RDONLY);
    SRD_SetHistory(0x6001);
    if (fd < 0) {
        return 0;
    }
    /* Step 2. Find its size by moving to the end, then go back to the start. */
    SRD_SetHistory(0x6100);
    size = SRD_SceLseek(fd, 0, SCE_SEEK_END);
    SRD_SetHistory(0x6101);
    if (size < 0) {
        return 0;
    }
    SRD_SetHistory(0x6200);
    ret = SRD_SceLseek(fd, 0, SCE_SEEK_SET);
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

/* Opens the files named in the table of known files, up to 13, and stores each one's file number (the console's number
   for an open file, which later reads name it by) and size in the table, so later opens can skip the slow open. In:
   `buf`, the table; `n`, how many names. Out: how many were opened. Failures are printed on the debug console. The game
   runs it only when files come from a developer's computer, not from the disc. The numbers 0x6600 to 0x6801 it notes in
   the disc reader's history (a list of recent steps kept for developers) mark each step. htCiLoadFcache and
   htci_load_flist call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
        fd = SRD_SceOpen(path, SCE_RDONLY);
        SRD_SetHistory(0x6601);
        if (fd < 0) {
            if (htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
                scePrintf(D_0021EDD8, path);
            }
            failed++;
            continue;
        }
        /* Store the file number and measure the size. Then the file is closed and opened again with the mode reads
           use (htci_open_mode, usually "don't wait").
           A mistake in CRI's code: the second open's file number is thrown away, so the table keeps the number of
           the file just closed; a later read through the table names a closed file. So opens through the table are
           not really ready. */
        files[i].fd = fd;
        opened++;
        files[i].size = htci_get_fsize_opened(fd);
        if (htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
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
    if (htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
        scePrintf(D_0021EE20, opened);
    }
    if (failed > 0) {
        if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
            scePrintf(D_0021EE38, '\n');   /* "HTCI: Error, Can't load all cache file." and a new line */
        }
    }
    return opened;
}

extern char D_0021EE68[], D_0021EE90[], D_0021EEB0[];

/* Closes every file kept open by the table of known files, and forgets the table. Each close is printed on the debug
   console unless printing is off. Out: 1, or 0 when there is no table. htCiLoadFcache and htci_load_flist call it.
   match: a note for programmers: this function must stay above htci_init_flist, as in the game; with the other order
   the compiler makes the last call differently.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
            if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
                scePrintf(D_0021EE68, path);
            }
        } else {
            closed++;
            if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
                scePrintf(D_0021EE90, path);
            }
        }
    }
    if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
        scePrintf(D_0021EEB0, closed);
    }
    htci_init_flist();
    return 1;
}

/* Finds a file by name in the table of known files. In: `out`, where to put its file number (the console's number for
   the open file) and size, both 0 when it is not there; `name`; `entries`, the table; `n`, how many names it holds.
   match: the name's place is one sum, as written, for the game's code. htci_get_finf calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c get_fstate
void get_fstate(HtCiFileLoc *out, const char *name, HtCiFileLoc *entries, int n)  {
    int i;
    /* Each name sits after all the file details: details count times 8 bytes, then i name slots. */
    for (i = 0; i < n; i++) {
        const char *entryName = (char *)entries + (htci_dir_table.nent * sizeof(HtCiFileLoc) + i *
                                                   (htci_dir_table.namelen + 1));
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
   size (both 0 when unknown). htCiOpen, htCiIsExistFile and htCiGetFileSize64 ask it first.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Sets how files on the developer's computer are opened. `mode` 1: read and wait for each read to finish (SCE_RDONLY).
   Anything else: the usual mode, read without waiting (SCE_RDONLY + SCE_NOWAIT, which together make 0x8001). The sound
   library's set-up for the developer's computer (ADXPS2_SetupHostFs, ADXPS2_SetRdModeHost) calls it.
   match: a note for programmers: the game's code tests 0 on its own before 1; a switch gives that, an if/else does not.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiSetOpenMode
void htCiSetOpenMode(int mode)  {
    switch (mode) {
    case 0:
        htci_open_mode = SCE_RDONLY | SCE_NOWAIT;
        break;
    case 1:
        htci_open_mode = mode;
        break;
    default:
        htci_open_mode = SCE_RDONLY | SCE_NOWAIT;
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

/* Gives the mode files on the developer's computer are opened in: 1 waits for each read; 0x8001 (SCE_RDONLY +
   SCE_NOWAIT, the usual) does not (see htCiSetOpenMode). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
   with a message after 6,553,590 tries, each followed by a short wait (htci_wait). In: `h`, the file record. The file
   is idle afterwards. htCiClose calls it when a file is closed in the middle of a read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void htCiStopTr(HtCiFile *h)  {
    int count = 0;

    if (h == 0) {
        htci_call_errfn(h, D_0021ED90);
        return;
    }
    /* Not reading: nothing to stop. */
    if ((unsigned char)h->state < HTCI_READING) {
        return;
    }
    /* Ask SRD to break off the read. */
    if (h->stm != 0) {
        SRD_Break(h->stm);
    }
    /* Run the reader and this device until the file is no longer reading. (htCiGetStat's answer is not used; the
       state is read straight from the record.) */
    while (1) {
        SRD_ExecServer();
        htCiExecServer();
        htCiGetStat(h);
        if (h->state != HTCI_READING) {
            break;
        }
        /* Give up after 6,553,590 tries (0x63FFF6). */
        count += 1;
        if (count > 0x63FFF6) {
            if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
                scePrintf(D_0021EDA8);
            }
            break;
        }
        htci_wait();
    }
    h->state = HTCI_IDLE;
    h->done = 0;
}

/* Loads a list of files on the developer's computer ahead of time and opens them all, so that opening one later is
   quick (but see the mistake noted at open_file_all). In: `flist`, the name of the list file (a text with one file name
   on each line); `fcbuf`, memory for the table; `fcsize`, its size in bytes; `maxflen`, the longest name. Out: the
   bytes of the table used; 0 when anything is missing or the list cannot be read. The sound library calls it when the
   game loads its list of files from the developer's computer (ADXPS2_LoadFcacheHost).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/htci.c htCiLoadFcache
int htCiLoadFcache(const char *flist, void *fcbuf, unsigned int fcsize, int maxflen)  {
    int n;
    int found;
    int stride;

    /* Step 1. Clear the memory the list text is read into, and close the files of any earlier table. */
    memset(htg_rbuf, 0, sizeof(htg_rbuf));
    if (htci_dir_table.files == 0) {
        htci_init_flist();
    }
    close_file_all();
    /* Step 2. Check the list name, the table memory and its size are given. */
    if (flist == 0) {
        return 0;
    }
    if (fcbuf == 0) {
        if (htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
            scePrintf(D_0021EEC8, fcbuf);
        }
        return 0;
    }
    if (fcsize == 0) {
        if (htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
            scePrintf(D_0021EEF8, fcsize);
        }
        return 0;
    }
    /* Step 3. Read the list file. */
    memset(fcbuf, 0, fcsize);
    if (htci_load_flist(flist, htg_rbuf) == 0) {
        if (htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
            scePrintf(D_0021EF28, flist);
        }
        htci_call_errfn(0, D_0021EF50);
        return 0;
    }
    /* Step 4. Turn its text into table entries and open each file. Each file takes maxflen + 9 bytes of the table: 8
       for its details, maxflen + 1 for its name and the name's end mark. The answer counts the details of every
       place the table has room for, and the names actually opened. */
    n = htci_analysis_flist(fcbuf, htg_rbuf, fcsize / (maxflen + 9), maxflen);
    stride = maxflen + 1;
    found = open_file_all(fcbuf, n);
    return fcsize / (maxflen + 9) * 8 + found * stride;
}

extern char D_0021EAD8[], D_0021EB08[], D_0021EB28[], D_0021EB50[]; /* the error messages */
extern char D_0021EB88[], D_0021EBB0[], D_0021EBE8[], D_0021EC18[];
extern int htg_ci_dbg_out_lv;

/* Gives the size in bytes of a file on the developer's computer, big enough for files over 4 gigabytes: from the table
   of known files, or by opening the file and moving to its end. In: `fname`, the name. Out: the size; 0 on any failure
   (reported as an error, and printed on the debug console, a developer's screen). htCiGetFileSize and htCiOpen call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    /* Step 2. Not known: open the file. Two special answers from the open count as failures, as the printed texts
       say: 0x10004, the second processor's file part is the wrong version; 19, no file numbers left. */
    if (loc.size == 0) {
        htci_conv_fname(fname, htci_path);
        SRD_SetHistory(0x4400);
        fd = SRD_SceOpen(htci_path, SCE_RDONLY);
        SRD_SetHistory(0x4401);
        if (fd < 0) {
            if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
                scePrintf(D_0021EB08, htci_path);
            }
            htci_call_errfn(0, D_0021EB28);
            return 0;
        }
        if (fd == 0x10004) {
            if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
                scePrintf(D_0021EB50);
            }
            htci_call_errfn(0, D_0021EB88);
            return 0;
        }
        if (fd == 19) {
            if (htg_ci_dbg_out_lv != HTCI_PRINT_NONE) {
                scePrintf(D_0021EBB0);
            }
            htci_call_errfn(0, D_0021EB88);
            return 0;
        }
        /* Step 3. Move to the start, then to the end; the position there is the size. */
        SRD_SetHistory(0x4600);
        SRD_SceLseek(fd, 0, SCE_SEEK_SET);
        SRD_SetHistory(0x4601);
        SRD_SetHistory(0x4600);
        size = SRD_SceLseek(fd, 0, SCE_SEEK_END);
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
   simply taken from there. In: `fname`; `atr`, not used; `rw`, 0 to read (writing is not allowed: anything else is an
   error). Out: the file record, or 0 on an error (reported to the game's error function). A file whose size comes out
   as 0 gives 0 with no error report; the record taken in Step 1 is not yet marked in use, so it stays free. The file
   layer reaches it through the host device's table of functions when the game opens a file.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
        if (htg_ci_dbg_out_lv == HTCI_PRINT_ALL) {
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
    h->nsct = (h->size + 2047) >> HTCI_BLOCK_SHIFT;
    h->end_fg = 0;
    h->state = HTCI_IDLE;
    h->used = 1;
    return h;
}
