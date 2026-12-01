// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define dvci_root_dir MPSLIB_version_str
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

CvFsVtbl *dvCiGetInterface(void);

void dvci_call_errfn(void *detail, const char *message);

int dvCiCdSearchFile(sceCdlFILE *fp, const char *name);

int dvci_is_exec_hn(void);

void dvCiExecHndl(DvCiFile *h);

void dvCiExecServer(void);

void dvCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context);

void dvci_to_large_to_yen(char *path);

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

int dvCiGetStat(DvCiFile *h);

int dvCiGetSctLen(void);

int dvCiGetNumTr(DvCiFile *h);

void dvCiSetOutputDebugLevel(int value);

int dvCiGetOutputDebugLevel(void);

void dvCiSetDvdLayer(unsigned int layer);

int dvCiGetDvdLayer(void);

int dvci_getfilesize32(const char *fname);

int dvci_getnumtr_upper();

int dvci_getnumtr_lower();

int dvci_filesize_upper();

int dvci_filesize_lower();

int dvCiOptFn1(void *obj, int code);

void dvci_conv_fname(const char *name, char *path);

char dvci_conv_cmp(char c);

int dvci_charicmp(char a, char b);

int dvci_stricmp(const char *a, const char *b);

int dvci_analysis_flist(char *buf, char *list, int listlen, int n, int nameLen);

int load_flist(const char *path, void *buf);

int search_fstate(DvCiFileLoc *files, int n);

void get_fp_from_fname(sceCdlFILE *out, const char *name, DvCiFileLoc *files, int n);

void dvci_init_flist(void);

int dvci_is_lsn_fname(const char *name);

int dvci_get_lsn_fname(const char *name, int *lsn, int *nsct);

int dvci_get_fstate(const char *name, sceCdlFILE *fp);

int dvCiLoadFcache(const char *path, char *buf, unsigned int size, int nameLen);

int dvCiSetFcache(char *list, int listlen, char *buf, unsigned int size, int nameLen);

int dvCiIsExistFcache(const char *name);

void dvCiSetRdMode(int trycount, int spindlctrl, int datapattern, int mode);

void dvCiSetRootDir(const char *path);


// src: DW4 src/cri/dvci.c dvCiGetRootDir
char *dvCiGetRootDir(void) __asm__("MPS_GetVersionStr");
char *dvCiGetRootDir(void) {
    return dvci_root_dir;
}

int dvCiSetSeekPos(int lsn);

extern char dvci_root_dir[264];
extern char dvci_dir_path[128];
