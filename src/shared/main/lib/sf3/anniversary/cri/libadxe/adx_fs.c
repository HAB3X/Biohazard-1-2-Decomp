// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_fs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/structs.h"

#include "sf3/private/libadxe/adx_crs.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_fcch.h"
#include "sf3/private/libadxe/adx_fini.h"
#include "sf3/private/libadxe/adx_fs.h"
#include "sf3/private/libadxe/adx_stmc.h"

#include "sf3/cri_adxf.h"
#include "sf3/sj.h"

#include "sf3/memory.h"
#if defined(_WIN32)
#include "sf3/string.h"
#endif

typedef struct {
    /* 0x000 */ struct _adxf_ptinfo* next;
    /* 0x004 */ Sint32 size;
    /* 0x008 */ Sint32 nfile;
    /* 0x00C */ Uint16 nentry;
    /* 0x00E */ Sint8 type;
    /* 0x00F */ Sint8 rev;
    /* 0x010 */ Sint8 fname[ADXF_FNAME_MAX];
    /* 0x110 */ void* curdir;
    /* 0x114 */ Sint32 ofst;
    /* 0x118 */ Uint16 top;
    Uint16 file_sizes[0];
} ADXF_PTINFO_SMALL;

extern void* adxf_ldpt_buf;
extern Sint32 adxf_ldpt_rdsct;
extern Sint32 adxf_tcnt[10];
extern Sint32 adxf_chkp_tcnt[10];
extern Sint8 adxf_ldpt_work[0x2100];

Sint32 adxf_LoadPtBothNw(Sint32 ptid, Sint32 arg1, Sint32 arg2, Char8* fname, void* dir, ADXF_PTINFO* ptinfo,
                         void* tmpbuf, Sint32 tbsize, Sint32 rev);

Sint32 ADXF_CALC_BYTE2SCT(Sint32 bytes);

void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, intptr_t prm_0, intptr_t prm_1, intptr_t prm_2);

void adxf_wait_1ms();

Sint32 adxf_ChkPrmPt(Uint32 ptid, void* ptinfo);



Sint32 ADXF_LoadPartitionNw(Sint32 ptid, Char8* fname, void* dir, void* ptinfo);

#if defined(TARGET_PS2)
#else
Sint32 ADXF_LoadPartitionFromAfsNw(Sint32 set_ptid, Sint32 rd_ptid, Sint32 rd_flid, void* ptinfo);
#endif



Sint32 ADXF_LoadPtNwEx(Sint32 ptid, Char8* fname, void* dir, void* ptinfo, void* tmpbuf, Sint32 tbsize);

#if defined(TARGET_PS2)
#else
Sint32 ADXF_LoadPtFromAfsNwEx(Sint32 set_ptid, Sint32 rd_ptid, Sint32 rd_flid, void* ptinfo, void* tmpbuf,
                              Sint32 tbsize);
#endif



Sint32 adxf_LoadPtBothNw(Sint32 ptid, Sint32 arg1, Sint32 arg2, Char8* fname, void* dir, ADXF_PTINFO* ptinfo,
                         void* tmpbuf, Sint32 tbsize, Sint32 rev);


// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_CloseLdptnwHn
void adxf_CloseLdptnwHn() {
    ADXF_Close(adxf_ldptnw_hn);
    adxf_ldptnw_hn = NULL;
    adxf_ldptnw_ptid = -1;
    adxf_flno = 0;
    adxf_ldpt_rdsct = 0;
}

void ADXF_StopPtLd();


// src: SF3 src/anniversary/cri/libadxe/adx_fs.c ADXF_GetPtStat
Sint32 ADXF_GetPtStat(Sint32 ptid) {
    return ADXF_GetPtStatEx(ptid);
}

#if defined(TARGET_PS2)
#else
Sint32 ADXF_GetPtStatEx(Sint32 ptid);
#endif

#if defined(TARGET_PS2)
#else
Sint32 ADXF_GetPtinfoSize(Sint32 ptid);
#endif

ADXF adxf_AllocAdxFs();


extern char D_0021BB00[];
// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_CreateAdxFs
ADXF adxf_CreateAdxFs() {
    ADXF adxf;
    ADXSTM stm;

    adxf = adxf_AllocAdxFs();

    if (adxf == NULL) {
        return NULL;
    }

    stm = ADXSTM_Create(NULL, 0x100);
    adxf->stm = stm;

    if (stm == NULL) {
        ADXERR_CallErrFunc1(D_0021BB00 /* "E02111001:can't create stm handle (adxf_CreateAdxFs)" */);
        return NULL;
    }

    adxf->stat = ADXF_STAT_STOP;
    adxf->rqrdsct = 0x200;
    adxf->used = 1;
    adxf->rdstpos = 0;
    adxf->rqsct = 0;
    adxf->rdsct = 0;
    adxf->sjflag = 0;
    adxf->sj = NULL;
    adxf->stopnw_flg = 0;

    return adxf;
}

Sint32 adxf_SetFileInfoEx(ADXF adxf, Char8* fname, void* dir);

ADXF ADXF_Open(Char8* fname, void* atr);


// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_SetAfsFileInfo
Sint32 adxf_SetAfsFileInfo(ADX_FS* adxf, Sint32 ptid, Sint32 flid) {
    Char8 fname[256];
    void* dir;
    Sint32 ofst;
    Sint32 fnsct;

    if (ADXF_GetFnameRangeEx(ptid, flid, fname, &dir, &ofst, &fnsct) < 0) {
        return ADXF_ERR_PRM;
    }

    adxf->ofst = ofst;
    adxf->dir = dir;
    adxf->unk38 = ADXF_GetFnameFromPt(ptid);
    adxf->skpos = 0;
    adxf->unk40 = fnsct;
    adxf->unk3C = ofst;

    ADXSTM_BindFile(adxf->stm, adxf->unk38, adxf->dir, adxf->unk3C, adxf->unk40);

    if (ADXSTM_GetStat(adxf->stm) == 4) {
        ADXSTM_ReleaseFile(adxf->stm);
        return ADXF_ERR_FATAL;
    }

    adxf->fnsct = fnsct;
    adxf->fsize = fnsct << 11;
    return ADXF_ERR_OK;
}


// src: SF3 src/anniversary/cri/libadxe/adx_fs.c ADXF_OpenAfs
ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid) {
    ADXF adxf;

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, 0, (intptr_t)ptid, (intptr_t)flid, -1);
    adxf = adxf_CreateAdxFs();

    if ((adxf != NULL) && (adxf_SetAfsFileInfo(adxf, ptid, flid) < 0)) {
        ADXF_Close(adxf);
        adxf = NULL;
    }

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, 1, (intptr_t)ptid, (intptr_t)flid, -1);
    return adxf;
}

void adxf_CloseSjStm(ADXF adxf);

void ADXF_Close(ADXF adxf);

void ADXF_CloseAll();

Sint32 adxf_read_sj32(ADXF adxf, Sint32 nsct, SJ sj);


#if defined(TARGET_PS2)
#else
Sint32 ADXF_ReadSj(ADXF adxf, Sint32 nsct, SJ sj);
#endif

Sint32 ADXF_ReadNw32(ADXF adxf, Sint32 nsct, void* buf);

Sint32 ADXF_ReadNw(ADXF adxf, Sint32 nsct, void* buf);

Sint32 ADXF_Stop(ADXF adxf);

Sint32 ADXF_StopNw(ADXF adxf);

void adxf_ExecOne(ADXF adxf);

void ADXF_ExecServer();

#if defined(TARGET_PS2)
#else
Sint32 ADXF_Seek(ADXF adxf, Sint32 pos, Sint32 type);
#endif

Sint32 ADXF_Tell(ADXF adxf);

Sint32 ADXF_GetFsizeSct(ADXF adxf);

#if defined(TARGET_PS2)
#else
Sint32 ADXF_GetFsizeByte(ADXF adxf);
#endif

#if defined(TARGET_PS2)
#else
Sint32 ADXF_GetNumReqSct(ADXF adxf, Sint32* seekpos);
#endif

#if defined(TARGET_PS2)
#else
Sint32 ADXF_GetNumReadSct(ADXF adxf);
#endif

Sint32 ADXF_GetStat(ADXF adxf);

Sint32 adxf_ChkPrmGfr(Uint32 ptid, Sint32 flid);

Sint32 ADXF_GetFnameRange(Sint32 ptid, Sint32 flid, Char8* fname, Sint32* ofst, Sint32* fnsct);

Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8* fname, void** dir, Sint32* ofst, Sint32* fnsct);

Char8* ADXF_GetFnameFromPt(Sint32 ptid);


#if defined(TARGET_PS2)
#else
void ADXF_SetReqRdSct(ADXF adxf, Sint32 nsct);
#endif

#if defined(TARGET_PS2)
#else
Sint32 ADXF_GetStatRead(ADXF adxf);
#endif

