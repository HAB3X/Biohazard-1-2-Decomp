// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define ADXF_GetFileSize func_00129CC8
#define ADXF_GetNumReadSct func_001299D8
#define ADXF_LoadPartition func_001282E0
#define ADXF_LoadPartitionFmgLongNw func_001283D0
#define ADXF_LoadPartitionFromAfsNw func_001283A8
#define ADXF_LoadPartitionNw func_00128400
#define ADXF_ReadSj func_001292B8
#define ADXF_SetOcbiSw func_00129C48
#define ADXF_Tell func_00129898
#define adxf_dcache_sw adxf_ocbi_fg
#define adxf_ldptnw_work D_001F3840
#define adxf_log adxf_cmd_hstry
#define adxf_log_cnt adxf_cmd_ncall
#define adxf_log_pos adxf_hstry_no
#include "dw4/string.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/sj.h"

extern struct AdxfHandle {
    signed char used;
    signed char stat;
    signed char sjflag;
    signed char stopnw;
    AdxStmObj *stm;
    SfdSj *sj;
    int fsize_sct;
    int fsize_byte;
    int ofst;
    int rqsct_ofst;
    int rqsct;
    int rdsct;
    void *buf;
    int bsize;
    int rqrdsct;
    int skpsct;
    void *dir;
    const char *fname;
    int stm_ofst;
    int stm_nsct;
};

extern struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;
     
    signed char rev;
    char fname[256];
    void *curdir;
    int base;
    unsigned int top;
};

typedef struct AdxfLogEntry {
    signed char id;
    signed char kind;
    unsigned short count;
    int prm0;
    int prm1;
    int prm2;
} AdxfLogEntry;

#define ADXF_HANDLE_COUNT 16

extern char *volatile adxf_build;
extern int adxf_init_cnt;
extern AdxfHandle adxf_obj[ADXF_HANDLE_COUNT];
extern AdxfPtInfo *adxf_ptinfo[256];
extern int adxf_dcache_sw;
extern AdxfLogEntry adxf_log[16];
extern unsigned short adxf_log_cnt[16];
extern int adxf_log_pos;
extern int adxf_ldptnw_nfile;
extern AdxfHandle *adxf_ldptnw_hn;
extern int adxf_ldptnw_ptid;
extern int adxf_ldptnw_stat;
extern int adxf_ldptnw_reserved;
extern unsigned char *adxf_ldptnw_buf;
extern int adxf_ldptnw_nsct;
extern char adxf_ldptnw_work[8528];

#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))


void ADXF_Ocbi(void *base, int length);

void ADXF_Init(void);

void ADXF_Finish(void);


int ADXF_CALC_BYTE2SCT(int bytes);


/* matching construct: sweep of all 120 orders of the entry stores */
void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);


void adxf_wait_1ms(void);


extern char D_002224E8[];
extern char D_00222520[];
int adxf_ChkPrmPt(unsigned int ptid, AdxfPtInfo *ptinfo);


// src: DW4 src/cri/adxf.c ADXF_LoadPartition
int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPartitionEx(ptid, fname, 0, ptinfo);
}


int ADXF_LoadPartitionEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo);


// src: DW4 src/cri/adxf.c ADXF_LoadPartitionNw
int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}


// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsNw
int ADXF_LoadPartitionFromAfsNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}


// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFmgLongNw
int ADXF_LoadPartitionFmgLongNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFmgLongNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}


// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsFmgLongNw
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) __asm__("ADXF_LoadPtFromAfsNw");
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsFmgLongNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}
int ADXF_GetPtStatEx__as_ADXF_GetPtStat(int ptid) __asm__("ADXF_GetPtStat");
int ADXF_GetPtStat__as_ADXF_GetPtStatEx(int ptid) __asm__("ADXF_GetPtStatEx");

int adxf_LoadPtBothNw(int ptid, int afsid, int flid, const char *fname, void *dir, AdxfPtInfo *ptinfo,
                 void *tmpbuf, int tbsize, int fmglong);


int ADXF_LoadPtNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize);


int ADXF_LoadPtFromAfsNwEx(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize);


int ADXF_LoadPtFmgLongNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize);


int ADXF_LoadPtFromAfsFmgLongNwEx(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize);

int adxf_LoadPtBothNw(int ptid, int afsid, int flid, const char *fname, void *dir, AdxfPtInfo *ptinfo,
                 void *tmpbuf, int tbsize, int fmglong);

void adxf_CloseLdptnwHn(void);


void ADXF_StopPtLd(void);


int ADXF_GetPtStatEx__as_ADXF_GetPtStat(int ptid);

#define ADXF_LE32(p) ((p)[0] | (p)[1] << 8 | (p)[2] << 16 | (p)[3] << 24)

int ADXF_GetPtStat__as_ADXF_GetPtStatEx(int ptid);


int ADXF_GetPtinfoSize(int ptid);


AdxfHandle *adxf_AllocAdxFs(void);

AdxfHandle *adxf_CreateAdxFs(void);

int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir);


AdxfHandle *ADXF_Open(const char *fname, void *dir);

int adxf_SetFileInfoRange(AdxfHandle *adxf, const char *fname, void *dir, int ofst, int nsct);

AdxfHandle *ADXF_OpenRange(const char *fname, void *dir, int ofst, int nsct);

int adxf_SetAfsFileInfo(AdxfHandle *adxf, int afsid, int flid);

AdxfHandle *ADXF_OpenAfs(int afsid, int flid);


void adxf_CloseSjStm(AdxfHandle *adxf);


void ADXF_Close(AdxfHandle *adxf);


void ADXF_CloseAll(void);


int adxf_read_sj32(AdxfHandle *adxf, int nsct, SfdSj *sj);


extern char D_00222770[];
extern char D_00222798[];
extern char D_002227C8[];
int ADXF_ReadSj32(AdxfHandle *adxf, int nsct, SfdSj *sj);


// src: DW4 src/cri/adxf.c ADXF_ReadSj
int ADXF_ReadSj(AdxfHandle *adxf, int nsct, SfdSj *sj) {
    return ADXF_ReadSj32(adxf, nsct, sj);
}


extern char D_002227F0[];
extern char D_00222818[];
extern char D_00222848[];
extern char D_00222870[];
int ADXF_ReadNw32(AdxfHandle *adxf, int nsct, void *buf);


extern char D_002228A0[];
int ADXF_ReadNw(AdxfHandle *adxf, int nsct, void *buf);

void adxf_CloseSjStm(AdxfHandle *adxf);


extern char D_002228D8[];
extern char D_00222900[];
int ADXF_Stop(AdxfHandle *adxf);


extern char D_00222930[];
extern char D_00222958[];
int ADXF_StopNw(AdxfHandle *adxf);


void adxf_ExecOne(AdxfHandle *adxf);


void ADXF_ExecServer(void);


extern char D_00222988[];
extern char D_002229B0[];
int ADXF_Seek(AdxfHandle *adxf, int ofst, int whence);


extern char D_002229D8[];
// src: DW4 src/cri/adxf.c ADXF_Tell
int ADXF_Tell(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_002229D8 /* "E9040827:'adxf' is NULL.(ADXF_Tell)" */);
        return -3;
    }
    return adxf->ofst;
}

int ADXF_GetFsizeSct(AdxfHandle *adxf);

int ADXF_GetFsizeByte(AdxfHandle *adxf);


extern char D_00222A30[];
int ADXF_GetNumReqSct(AdxfHandle *adxf, int *ofst);


extern char D_00222A60[];
// src: DW4 src/cri/adxf.c ADXF_GetNumReadSct
int ADXF_GetNumReadSct(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A60 /* "E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)" */);
        return -3;
    }
    return adxf->rdsct;
}


extern char D_00222A90[];
// src: DW4 src/cri/adxf.c ADXF_GetStat
int ADXF_GetStat(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A90 /* "E9040832:'adxf' is NULL.(ADXF_GetStat)" */);
        return -3;
    }
    return adxf->stat;
}


extern char D_00222AB8[];
extern char D_00222AE0[];
int adxf_ChkPrmGfr(unsigned int ptid, int flid);


int ADXF_GetFnameRange(int ptid, int flid, char *fname, int *ofst, int *nsct);


int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *nsct);


char *ADXF_GetFnameFromPt(int ptid);


// src: DW4 src/cri/adxf.c ADXF_SetOcbiSw
void ADXF_SetOcbiSw(int sw) {
    adxf_dcache_sw = sw;
}


extern char D_00222B08[];
void ADXF_SetReqRdSct(AdxfHandle *adxf, int rqrdsct);


int ADXF_GetStatRead(AdxfHandle *adxf);


// src: DW4 src/cri/adxf.c ADXF_GetFileSize
int ADXF_GetFileSize(const char *fname) {
    return cvFsGetFileSize(fname);
}
