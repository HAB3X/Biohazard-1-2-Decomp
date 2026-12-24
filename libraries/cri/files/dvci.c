// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > dvci.c */
/* CRI disc file system (DVCI): the device "files on the CD or DVD": its file table, settings and state calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dvci.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define dvci_dir_table dvg_flist_tbl
#define dvci_files dvg_ci_obj
#define dvci_option dvg_ci_dbg_out_lv
#define dvci_rd_sync dvg_ci_rdmode
#define dvci_rdmode dvg_ci_cdrmode
#define dvci_root_dir dvg_ci_root_dir
#ifdef VERSION_F2   /* File 2's names for these */
#define dvci_err_func dvg_ci_err_func
#define dvci_err_obj dvg_ci_err_obj
#define dvci_lock dvci_execserver_enter_flg
#define dvCiExecHndl func_00139390
#endif
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/cri_srd.h"
#include "cri/dvci.h"

typedef struct DvCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    signed char instat;     /* 0x03 */
    unsigned int size;      /* 0x04 */
    int nsct;               /* 0x08 */
    int pos;                /* 0x0c */
    int req;                /* 0x10 */
    int done;               /* 0x14 */
    char *buf;              /* 0x18 */
    SrdObj *stm;            /* 0x1c */
    sceCdlFILE fp;          /* 0x20 */
    sceCdRMode rmode;       /* 0x44 */
} DvCiFile;

typedef struct DvCiFileLoc {
    unsigned int lsn;
    unsigned int size;
} DvCiFileLoc;

typedef struct DvCiTable {
    int files;
    int nfiles;
    int nent;
    int namelen;
} DvCiTable;

extern char *volatile dvci_build;
extern void (*dvci_err_func)(void *context, const char *message, void *detail);
extern void *dvci_err_obj;
extern int dvci_layer;
extern int dvci_lock;
extern CvFsVtbl dvci_vtbl;
extern DvCiFile dvci_files[40];
extern DvCiTable dvci_dir_table;
extern sceCdRMode dvci_rdmode;
extern int dvci_rd_sync;
extern int dvci_option;
char dvci_root_dir[264] = {0};
int dvci_get_fstate(const char *name, sceCdlFILE *fp);

/* Gives the game disc device's table of file functions, for adding it to the file layer. It also sets the device's
   starting folder to the disc's top folder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiGetInterface
CvFsVtbl *dvCiGetInterface(void) {
    dvci_build;
    dvCiSetRootDir(0);
    return &dvci_vtbl;
}

/* Hands an error message from the game disc device to the registered error function, if there is one.
   Games: Both games; File 2 also has its own copy in dvci_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_call_errfn
void dvci_call_errfn(void *detail, const char *message) {
    if (dvci_err_func != 0) {
        dvci_err_func(dvci_err_obj, message, detail);
    }
}

/* Searches the game disc for a file by name, on the disc layer chosen earlier, noting the call for the hang-finding
   history. In: `fp`, where to put the file's position and size; `name`. Out: the drive library's result, 0 when not
   found.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiCdSearchFile
int dvCiCdSearchFile(sceCdlFILE *fp, const char *name) {
    int result;
    SRD_SetHistory(0x8000);
    result = sceCdLayerSearchFile(fp, name, dvci_layer);
    SRD_SetHistory(0x8001);
    return result;
}

/* Says whether any open file on the game disc is being read right now. Out: 1 when one is.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_is_exec_hn
int dvci_is_exec_hn(void) {
    int i;
    for (i = 0; i < 40; i++) {
        if (dvci_files[i].used == 1 && dvci_files[i].state == 2) {
            return 1;
        }
    }
    return 0;
}

void dvCiExecHndl(DvCiFile *h);

/* Does one round of work for every open file on the game disc. If it is called again while a round is running, the
   second call does nothing.
   Games: Both games; File 2 also has its own copy in dvci_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiExecServer
void dvCiExecServer(void) {
    int i;
    if (SVM_TestAndSet(&dvci_lock) != 0) {
        for (i = 0; i < 40; i++) {
            if (dvci_files[i].used == 1) {
                dvCiExecHndl(&dvci_files[i]);
            }
        }
        dvci_lock = 0;
    }
}

/* Registers the function the game disc device reports errors to, and a value handed to it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiEntryErrFunc
void dvCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context) {
    dvci_err_func = callback;
    dvci_err_obj = context;
}

/* Puts a path in the form the disc's file system uses: capitals, and backslashes in place of slashes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_to_large_to_yen
void dvci_to_large_to_yen(char *path) {
    unsigned int len;
    unsigned int i;
    len = strlen(path);
    for (i = 0; i < len; i++) {
        if (path[i] == '/') {
            path[i] = '\\';
        }
        if ((unsigned char)path[i] >= 'a' && (unsigned char)path[i] <= 'z') {
            path[i] -= 32;
        }
    }
}

extern char D_0021E868[];

/* Gives the state of an open file on the game disc: 0 idle, 1 read finished, 2 reading, 3 failed. A missing record is
   reported as an error and gives 0.
   Games: Both games; File 2 also has its own copy in dvci_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiGetStat
int dvCiGetStat(DvCiFile *h) {
    if (h == 0) {
        dvci_call_errfn(0, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }
    return h->state;
}

/* Gives the game disc's block size: always 2,048 bytes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiGetSctLen
int dvCiGetSctLen(void) {
    return 0x800;
}

/* Says how many bytes the last read on a disc file brought, once it has finished; 0 in any other state.
   Games: Both games; File 2 also has its own copy in func_00139CA8_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiGetNumTr
int dvCiGetNumTr(DvCiFile *h) {
    if (h == 0) {
        dvci_call_errfn(0, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }
    if (h->state == 1) {
        return h->done << 11;
    }
    return 0;
}

/* Gives how much the game disc device prints for developers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiGetOutputDebugLevel
int dvCiGetOutputDebugLevel(void) {
    return dvci_option;
}

/* Chooses which layer of a two-layer disc files are looked up on, 0 or 1. Any other number counts as 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiSetDvdLayer
void dvCiSetDvdLayer(unsigned int layer) {
    dvci_layer = layer;
    if (layer >= 2) {
        dvci_layer = 0;
    }
}

/* Says which disc layer files are looked up on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiGetDvdLayer
int dvCiGetDvdLayer(void) {
    return dvci_layer;
}

int dvci_getfilesize32(const char *fname);

/* Gives the upper half of the 64-bit count of bytes a disc read has brought.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_getnumtr_upper
int dvci_getnumtr_upper(h)
    DvCiFile *h;
{
    return (long)h->done * 2048 >> 32;
}

/* Gives the lower half of the 64-bit count of bytes a disc read has brought.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_getnumtr_lower
int dvci_getnumtr_lower(h)
    DvCiFile *h;
{
    return ((long long)h->done << 11) & 0xFFFFFFFF;
}

/* Gives the upper half of a disc file's size as a 64-bit number: always 0, since disc files stay under 4 gigabytes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_filesize_upper
int dvci_filesize_upper(fname)
    const char *fname;
{
    return 0;
}

/* Gives the lower half of a disc file's size as a 64-bit number.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_filesize_lower
int dvci_filesize_lower(fname)
    const char *fname;
{
    return dvci_getfilesize32(fname);
}

/* The game disc device's "anything else" function. In: `obj`, the file or path; `code`, which request: the halves of
   the 64-bit byte count, the halves of a 64-bit file size, or "do you handle 64-bit sizes" (answer 1). Out: the
   answer, 0 for an unknown request or no `obj`.
   Games: Both games; File 2 also has its own copy in func_00139E40_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiOptFn1
int dvCiOptFn1(void *obj, int code) {
    /* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's
       exact machine code. the four calls pass nothing (obj is still in the argument register); with obj written out
       it is first copied to another register. That needs the old-style definitions above. */
    int result;
    result = 0;
    if (obj == 0) {
        return 0;
    }
    switch (code) {
    case CVFS_OPT_NUM_TR64_HIGH:
        result = dvci_getnumtr_upper();
        break;
    case CVFS_OPT_NUM_TR64_LOW:
        result = dvci_getnumtr_lower();
        break;
    case CVFS_OPT_FILE_SIZE64_HIGH:
    case CVFS_OPT_FILE_SIZE_EX64_HIGH:
        result = dvci_filesize_upper();
        break;
    case CVFS_OPT_FILE_SIZE64_LOW:
    case CVFS_OPT_FILE_SIZE_EX64_LOW:
        result = dvci_filesize_lower();
        break;
    case CVFS_OPT_FSYS64_INFO:
        result = 1;
        break;
    }
    return result;
}

extern char D_0021E8F0[];
extern char D_0021E8F8[];

/* Makes the full disc path of a file name: the device's starting folder in front, the version mark ";1" at the end if
   it is not there, and the whole in capitals with backslashes. In: `name`; `path`, where to write.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_conv_fname
void dvci_conv_fname(const char *name, char *path) {
    char c;
    strcpy(path, dvci_root_dir);
    c = *name;
    if (c != '/' && c != '\\') {
        strcat(path, D_0021E8F0 /* "\\" */);
    }
    strcat(path, name);
    if (strcmp(path + strlen(path) - 2, D_0021E8F8 /* ";1" */) != 0) {
        strcat(path, D_0021E8F8 /* ";1" */);
    }
    dvci_to_large_to_yen(path);
}

/* Puts one character in the form file names are compared in: capitals, and a slash for a backslash.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_conv_cmp
char dvci_conv_cmp(char c) {
    char upper;
    upper = c;
    if ((unsigned int)(upper - 'a') < 26) {
        upper -= 32;
    }
    return ((c ^ 0x5C) != 0) ? upper : 0x2F;
}

/* Says whether two characters of a file name count as the same (capitals and slash direction aside). Out: 0 when the
   same, -1 when not.
   Games: Both games; File 2 also has its own copy in func_00139FE8_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_charicmp
int dvci_charicmp(char a, char b) {
    int ca;
    ca = dvci_conv_cmp(a);
    return ((ca ^ dvci_conv_cmp(b)) != 0) ? -1 : 0;
}

/* Says whether two file names count as the same (capitals and slash direction aside). Out: 0 when the same, -1 when
   not.
   Games: Both games; File 2 also has its own copy in func_0013A040_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_stricmp
int dvci_stricmp(const char *a, const char *b) {
    int len;
    int i;
    len = strlen(a);
    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (dvci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }
    return 0;
}

/* Splits a text of file names, one on each line, into the table of disc files. In: `buf`, the table's memory; `list`,
   `listlen`, the text; `n`, the most names; `nameLen`, the longest name. Out: how many names were taken. The names go
   behind the room kept for each file's position and size.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvci_analysis_flist
int dvci_analysis_flist(char *buf, char *list, int listlen, int n, int nameLen) {
    int i;
    int start;
    int count;
    int len;
    char *dst;
    i = 0;
    count = 0;
    start = 0;
    /* For each line: trim the line-end characters, copy the name into the table in the disc's form, and end it with a
       0. */
    while (list[i] != 0) {
        if (list[i] == '\n' || list[i] == 0) {
            if (list[i + 1] == '\n' || list[i + 1] == 0) {
                i++;
            }
            len = i - start;
            if (list[i - 1] == '\n' || list[i - 1] == '\r') {
                list[i - 1] = 0;
            }
            if (list[i - 2] == '\n' || list[i - 2] == '\r') {
                list[i - 2] = 0;
            }
            dst = buf + (n * sizeof(DvCiFileLoc) + count * (nameLen + 1));
            memcpy(dst, list + start, len);
            dvci_to_large_to_yen(dst);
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
        if (i > listlen) {
            break;
        }
    }
    /* Note the table as the one in use, if none was. */
    if (dvci_dir_table.files == 0) {
        dvci_dir_table.files = (int)buf;
        dvci_dir_table.nfiles = count;
        dvci_dir_table.nent = n;
        dvci_dir_table.namelen = nameLen;
    }
    return count;
}

extern char D_0021E9B0[], D_0021E9E0[]; /* the two warnings about a missing buffer and a zero size */
extern char dvg_rbuf[];
void dvci_init_flist(void);
int search_fstate(DvCiFileLoc *files, int n);

/* Builds the table of disc files from a text of file names already in memory, and looks every file up on the disc
   once. In: `list`, `listlen`, the text; `buf`, `size`, the table's memory; `nameLen`, the longest name. Out: the
   bytes of the table used; 0 when anything is missing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiSetFcache
int dvCiSetFcache(char *list, int listlen, char *buf, unsigned int size, int nameLen) {
    int n;
    int found;

    /* Step 1. Forget any earlier table. */
    memset(dvg_rbuf, 0, 4096);
    if (dvci_dir_table.files != 0) {
        dvci_init_flist();
    }
    if (list == 0 || buf == 0 || listlen == 0 || size == 0) {
        dvci_init_flist();
    }
    /* Step 2. Check the things needed are there. */
    if (list == 0) {
        return 0;
    }
    if (buf == 0) {
        if (dvci_option == 0) {
            scePrintf(D_0021E9B0, 0);
        }
        return 0;
    }
    if (listlen == 0 || size == 0) {
        if (dvci_option == 0) {
            scePrintf(D_0021E9E0, 0);
        }
        return 0;
    }
    /* Step 3. Split the text into names, then find each file's position and size on the disc. */
    n = dvci_analysis_flist(buf, list, listlen, size / (nameLen + 9), nameLen);
    found = search_fstate((DvCiFileLoc *)buf, n);
    return size / (nameLen + 9) * 8 + found * (nameLen + 1);
}

/* Says whether the table of disc files knows where a file is. Out: 1 when it does.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiIsExistFcache
int dvCiIsExistFcache(const char *name) {
    sceCdlFILE fp;
    dvci_get_fstate(name, &fp);
    return fp.lsn != 0;
}

/* Sets how the disc is read: how many tries, the drive's speed control, the data layout, and whether reads wait until
   they finish.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiSetRdMode
void dvCiSetRdMode(int trycount, int spindlctrl, int datapattern, int mode) {
    dvci_rdmode.trycount = trycount;
    dvci_rdmode.spindlctrl = spindlctrl;
    dvci_rdmode.datapattern = datapattern;
    dvci_rd_sync = mode;
}

/* Gives the starting folder the game disc device puts in front of file names.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiGetRootDir
char *dvCiGetRootDir(void) {
    return dvci_root_dir;
}

/* Asks the disc reader to move the drive's head to a block ahead of time.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dvci.c dvCiSetSeekPos
int dvCiSetSeekPos(int lsn) {
    return SRD_SetDvdSeekPos(lsn);
}
