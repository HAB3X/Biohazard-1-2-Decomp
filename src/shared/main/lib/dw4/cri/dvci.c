// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define dvci_dir_table dvg_flist_tbl
#define dvci_files dvg_ci_obj
#define dvci_option dvg_ci_dbg_out_lv
#define dvci_rd_sync dvg_ci_rdmode
#define dvci_rdmode dvg_ci_cdrmode
#define dvci_root_dir dvg_ci_root_dir
#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdlib.h"
#include "dw4/string.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/dvci.h"
#include "dw4/cri/htci.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"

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

void dvCiExecServer(void);
void dvCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context);
int dvCiGetFileSize(const char *fname);
DvCiFile *dvCiOpen(const char *fname, void *atr, int rw);
void dvCiClose(DvCiFile *h);
int dvCiSeek(DvCiFile *h, int offset, int origin);
int dvCiTell(DvCiFile *h);
int dvCiReqRd(DvCiFile *h, int nsct, char *buf);
void dvCiStopTr(DvCiFile *h);
int dvCiGetStat(DvCiFile *h);
int dvCiGetSctLen(void);
int dvCiGetNumTr(DvCiFile *h);
int dvCiIsExistFileOnDisc(const char *name);
int dvCiOptFn1(void *obj, int code);

extern char *volatile dvci_build;
extern void (*dvci_err_func)(void *context, const char *message, void *detail);
extern void *dvci_err_obj;
extern int dvci_layer;
extern int dvci_lock;
extern CvFsVtbl dvci_vtbl;
extern DvCiFile dvci_files[40];
extern char dvci_path[304];
extern DvCiTable dvci_dir_table;
extern sceCdRMode dvci_rdmode;
extern int dvci_rd_sync;
extern int dvci_option;
extern char dvci_root_dir[264];
extern char dvci_dir_path[128];
extern char dvci_dir_buf[4096];

void dvci_to_large_to_yen(char *path);
void dvCiStopTr(DvCiFile *h);
int dvCiGetStat(DvCiFile *h);
void dvci_conv_fname(const char *name, char *path);
void get_fp_from_fname(sceCdlFILE *out, const char *name, DvCiFileLoc *files, int n);
int dvci_get_fstate(const char *name, sceCdlFILE *fp);


// src: DW4 src/cri/dvci.c dvCiGetInterface
CvFsVtbl *dvCiGetInterface(void) {
    dvci_build;
    dvCiSetRootDir(0);
    return &dvci_vtbl;
}


// src: DW4 src/cri/dvci.c dvci_call_errfn
void dvci_call_errfn(void *detail, const char *message) {
    if (dvci_err_func != 0) {
        dvci_err_func(dvci_err_obj, message, detail);
    }
}


// src: DW4 src/cri/dvci.c dvCiCdSearchFile
int dvCiCdSearchFile(sceCdlFILE *fp, const char *name) {
    int result;
    SRD_SetHistory(0x8000);
    result = sceCdLayerSearchFile(fp, name, dvci_layer);
    SRD_SetHistory(0x8001);
    return result;
}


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


// src: DW4 src/cri/dvci.c dvCiEntryErrFunc
void dvCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context) {
    dvci_err_func = callback;
    dvci_err_obj = context;
}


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

int dvCiIsExistFileOnDisc(const char *name);

int dvCiGetFileSize(const char *fname);

DvCiFile *dvci_alloc(void);

void dvci_free(DvCiFile *h);

DvCiFile *dvCiOpen(const char *fname, void *atr, int rw);

void dvCiClose(DvCiFile *h);

int dvCiSeek(DvCiFile *h, int offset, int origin);

int dvCiTell(DvCiFile *h);

int dvCiReqRd(DvCiFile *h, int nsct, char *buf);

void dvCiStopTr(DvCiFile *h);


extern char D_0021E868[];
// src: DW4 src/cri/dvci.c dvCiGetStat
int dvCiGetStat(DvCiFile *h) {
    if (h == 0) {
        dvci_call_errfn(0, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }
    return h->state;
}


// src: DW4 src/cri/dvci.c dvCiGetSctLen
int dvCiGetSctLen(void) {
    return 0x800;
}


extern char D_0021E868[];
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

void dvCiSetOutputDebugLevel(int value);


// src: DW4 src/cri/dvci.c dvCiGetOutputDebugLevel
int dvCiGetOutputDebugLevel(void) {
    return dvci_option;
}


// src: DW4 src/cri/dvci.c dvCiSetDvdLayer
void dvCiSetDvdLayer(unsigned int layer) {
    dvci_layer = layer;
    if (layer >= 2) {
        dvci_layer = 0;
    }
}


// src: DW4 src/cri/dvci.c dvCiGetDvdLayer
int dvCiGetDvdLayer(void) {
    return dvci_layer;
}

int dvci_getfilesize32(const char *fname);


// src: DW4 src/cri/dvci.c dvci_getnumtr_upper
int dvci_getnumtr_upper(h)
    DvCiFile *h; {
    return (long)h->done * 2048 >> 32;
}


// src: DW4 src/cri/dvci.c dvci_getnumtr_lower
int dvci_getnumtr_lower(h)
    DvCiFile *h; {
    return ((long long)h->done << 11) & 0xFFFFFFFF;
}


// src: DW4 src/cri/dvci.c dvci_filesize_upper
int dvci_filesize_upper(fname)
    const char *fname; {
    return 0;
}


// src: DW4 src/cri/dvci.c dvci_filesize_lower
int dvci_filesize_lower(fname)
    const char *fname; {
    return dvci_getfilesize32(fname);
}


/* matching construct: old-style getter definitions called with no arguments; retail never loads a0 before these calls */
// src: DW4 src/cri/dvci.c dvCiOptFn1
int dvCiOptFn1(void *obj, int code) {
    int result;
    result = 0;
    if (obj == 0) {
        return 0;
    }
    switch (code) {
    case 200:
        result = dvci_getnumtr_upper();
        break;
    case 201:
        result = dvci_getnumtr_lower();
        break;
    case 202:
    case 204:
        result = dvci_filesize_upper();
        break;
    case 203:
    case 205:
        result = dvci_filesize_lower();
        break;
    case 299:
        result = 1;
        break;
    }
    return result;
}


extern char D_0021E8F0[];
extern char D_0021E8F8[];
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


// src: DW4 src/cri/dvci.c dvci_conv_cmp
char dvci_conv_cmp(char c) {
    char upper;
    upper = c;
    if ((unsigned int)(upper - 'a') < 26) {
        upper -= 32;
    }
    return ((c ^ 0x5C) != 0) ? upper : 0x2F;
}


// src: DW4 src/cri/dvci.c dvci_charicmp
int dvci_charicmp(char a, char b) {
    int ca;
    ca = dvci_conv_cmp(a);
    return ((ca ^ dvci_conv_cmp(b)) != 0) ? -1 : 0;
}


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
    if (dvci_dir_table.files == 0) {
        dvci_dir_table.files = (int)buf;
        dvci_dir_table.nfiles = count;
        dvci_dir_table.nent = n;
        dvci_dir_table.namelen = nameLen;
    }
    return count;
}

int load_flist(const char *path, void *buf);

int search_fstate(DvCiFileLoc *files, int n);

void get_fp_from_fname(sceCdlFILE *out, const char *name, DvCiFileLoc *files, int n);

void dvci_init_flist(void);

int dvci_is_lsn_fname(const char *name);

int dvci_get_lsn_fname(const char *name, int *lsn, int *nsct);

int dvci_get_fstate(const char *name, sceCdlFILE *fp);

int dvCiLoadFcache(const char *path, char *buf, unsigned int size, int nameLen);

int dvCiSetFcache(char *list, int listlen, char *buf, unsigned int size, int nameLen);


// src: DW4 src/cri/dvci.c dvCiIsExistFcache
int dvCiIsExistFcache(const char *name) {
    sceCdlFILE fp;
    dvci_get_fstate(name, &fp);
    return fp.lsn != 0;
}


// src: DW4 src/cri/dvci.c dvCiSetRdMode
void dvCiSetRdMode(int trycount, int spindlctrl, int datapattern, int mode) {
    dvci_rdmode.trycount = trycount;
    dvci_rdmode.spindlctrl = spindlctrl;
    dvci_rdmode.datapattern = datapattern;
    dvci_rd_sync = mode;
}

void dvCiSetRootDir(const char *path);


// src: DW4 src/cri/dvci.c dvCiGetRootDir
char *dvCiGetRootDir(void) {
    return dvci_root_dir;
}


// src: DW4 src/cri/dvci.c dvCiSetSeekPos
int dvCiSetSeekPos(int lsn) {
    return SRD_SetDvdSeekPos(lsn);
}

extern char dvci_root_dir[264];
extern char dvci_dir_path[128];
