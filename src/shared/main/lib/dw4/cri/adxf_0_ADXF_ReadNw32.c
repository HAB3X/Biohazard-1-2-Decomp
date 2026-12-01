// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define adxf_dcache_sw adxf_ocbi_fg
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

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);

void adxf_wait_1ms(void);

int adxf_ChkPrmPt(unsigned int ptid, AdxfPtInfo *ptinfo);

int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo);

int ADXF_LoadPartitionEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo);

int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo);

int ADXF_LoadPartitionFromAfsNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo);

int ADXF_LoadPartitionFmgLongNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo);

int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo);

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

int ADXF_GetPtStatEx(int ptid);

#define ADXF_LE32(p) ((p)[0] | (p)[1] << 8 | (p)[2] << 16 | (p)[3] << 24)

int ADXF_GetPtStat(int ptid);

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

int ADXF_ReadSj32(AdxfHandle *adxf, int nsct, SfdSj *sj);

int ADXF_ReadSj(AdxfHandle *adxf, int nsct, SfdSj *sj);


extern char D_0021BBF0[];
extern char D_0021BC18[];
extern char D_0021BC48[];
extern char D_0021BC70[];
// src: DW4 src/cri/adxf.c ADXF_ReadNw32
int ADXF_ReadNw32(AdxfHandle *adxf, int nsct, void *buf) {
    SfdSj *sj;
    int size;
    int ret;
    adxf_SetCmdHstry(4, 0, (int)adxf, nsct, (int)buf);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BBF0 /* "E9040816:'adxf' is NULL.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1(D_0021BC18 /* "E9040817:'nsct' is negative.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (buf == 0) {
        ADXERR_CallErrFunc1(D_0021BC48 /* "E9040818:'buf' is NULL.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (adxf->stat == 2)
        return 0;
    if (adxf->sj != 0) {
        ADXERR_CallErrFunc1(D_0021BC70 /* "E9040821:'sj' must be NULL.(ADXF_ReadNw32)" */);
        return -1;
    }
    size = nsct << 11;
    sj = SJRBF_Create(buf, size, 0);
    if (sj == 0)
        return -2;
    ADXCRS_Lock();
    adxf->buf = buf;
    adxf->sj = sj;
    adxf->bsize = size;
    if (adxf_dcache_sw == 1)
        ADXF_Ocbi(buf, size);
    ADXCRS_Unlock();
    ret = adxf_read_sj32(adxf, nsct, adxf->sj);
    if (ret <= 0) {
        ADXCRS_Lock();
        if (adxf->sj != 0) {
            adxf->sj->vtbl->destroy(adxf->sj);
            adxf->sj = 0;
        }
        ADXCRS_Unlock();
    }
    adxf->sjflag = 0;
    adxf_SetCmdHstry(4, 1, (int)adxf, nsct, (int)buf);
    return ret;
}

int ADXF_ReadNw(AdxfHandle *adxf, int nsct, void *buf);

void adxf_CloseSjStm(AdxfHandle *adxf);

int ADXF_Stop(AdxfHandle *adxf);

int ADXF_StopNw(AdxfHandle *adxf);

void adxf_ExecOne(AdxfHandle *adxf);

void ADXF_ExecServer(void);

int ADXF_Seek(AdxfHandle *adxf, int ofst, int whence);

int ADXF_Tell(AdxfHandle *adxf);

int ADXF_GetFsizeSct(AdxfHandle *adxf);

int ADXF_GetFsizeByte(AdxfHandle *adxf);

int ADXF_GetNumReqSct(AdxfHandle *adxf, int *ofst);

int ADXF_GetNumReadSct(AdxfHandle *adxf);

int ADXF_GetStat(AdxfHandle *adxf);

int adxf_ChkPrmGfr(unsigned int ptid, int flid);

int ADXF_GetFnameRange(int ptid, int flid, char *fname, int *ofst, int *nsct);

int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *nsct);

char *ADXF_GetFnameFromPt(int ptid);

void ADXF_SetOcbiSw(int sw);

void ADXF_SetReqRdSct(AdxfHandle *adxf, int rqrdsct);

int ADXF_GetStatRead(AdxfHandle *adxf);

int ADXF_GetFileSize(const char *fname);
