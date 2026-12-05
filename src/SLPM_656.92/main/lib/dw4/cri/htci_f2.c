// cc: ee-gcc2.96 -O2 -G0
/* CRI HTCI file system functions. */
#define htci_files htg_ci_obj
#include "dw4/cri/cri_cvfs.h"
#include "dw4/string.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/htci.h"
#include "dw4/cri/adxmsg.h"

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
HtCiFile *htCiOpen(const char *fname, void *atr, int rw);
void htCiClose(HtCiFile *h);
int htCiSeek(HtCiFile *h, int offset, int origin);
int htCiTell(HtCiFile *h);
int htCiReqRd(HtCiFile *h, int nsct, char *buf);
void htCiStopTr(HtCiFile *h);
int htCiGetStat(HtCiFile *h);
int htCiGetSctLen(void);
int htCiGetNumTr(HtCiFile *h);
int htCiIsExistFileOnHost(const char *name);
int htCiOptFn1(void *obj, int code);

extern HtCiFile htci_files[13];
extern char htci_root_dir[264];
extern char htci_prefix[40];

long htCiGetFileSize64(const char *fname);
void htCiStopTr(HtCiFile *h);
int htCiGetStat(HtCiFile *h);
void htci_conv_fname(const char *name, char *out);
int htci_analysis_flist(char *buf, char *list, int n, int nameLen);
int open_file_all(HtCiFileLoc *files, int n);
int close_file_all(void);
void htci_init_flist(void);
void htci_get_finf(const char *name, HtCiFileLoc *loc);

void htCiExecServer(void);

void htCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context);

int htCiIsExistFileOnHost(const char *name);

int htCiGetFileSize(const char *fname);

long htCiGetFileSize64(const char *fname);

// src: DW4 src/cri/htci.c htci_alloc
HtCiFile *htci_alloc(void) {
    HtCiFile *found = 0;
    int i;
    for (i = 0; i < 13; i++) {
        if (htci_files[i].used == 0) {
            found = &htci_files[i];
        }
    }
    return found;
}

HtCiFile *htCiOpen(const char *fname, void *atr, int rw);

void htCiClose(HtCiFile *h);

int htCiSeek(HtCiFile *h, int offset, int origin);

int htCiTell(HtCiFile *h);

int htCiReqRd(HtCiFile *h, int nsct, char *buf);

void htCiStopTr(HtCiFile *h);

int htCiGetStat(HtCiFile *h);

int htCiGetSctLen(void);

int htCiGetNumTr(HtCiFile *h);

int htCiOptFn1(void *obj, int code);

void htci_conv_fname(const char *name, char *out);

int htci_analysis_flist(char *buf, char *list, int n, int nameLen);

int open_file_all(HtCiFileLoc *files, int n);

int close_file_all(void);

void htci_init_flist(void);

void htci_get_finf(const char *name, HtCiFileLoc *loc);

extern char htci_root_dir[264];
extern char htci_prefix[40];
