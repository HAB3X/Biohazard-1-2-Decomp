// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define adxsjd_objs adxsjd_obj
#include "dw4/cri/adxsjd_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/string.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adxdcd.h"

#define ADXSJD_MAX_HDR 0xc800
#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))

extern int sfa_init_cnt;
extern int adxsjd_use_reserved;
extern void (*adxsjd_header_hook)(AdxbObj *adxb, int rate);
extern AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ];

void adxsjd_decode_prep(AdxSjdObj *sjd);
short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap);
void adxsjd_decexec_start(AdxSjdObj *sjd);
void adxsjd_decexec_end(AdxSjdObj *sjd);

void SFA_Init(void);

void SFA_Finish(void);


// src: DW4 src/cri/adxsjd.c ADXSJD_Init
void ADXSJD_Init(void) {
    ADXB_Init();
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}

void ADXSJD_Finish(void);

void adxsjd_clear(AdxSjdObj *sjd);

AdxSjdObj *ADXSJD_Create(SfdSj *sji, int nch, SfdSj **sjo);

void ADXSJD_Destroy(AdxSjdObj *sjd);

char ADXSJD_GetStat(AdxSjdObj *sjd);

void ADXSJD_SetInSj(AdxSjdObj *sjd, SfdSj *sji);

void ADXSJD_SetOutSj(AdxSjdObj *sjd, int ch, SfdSj *sjo);

void ADXSJD_SetMaxDecSmpl(AdxSjdObj *sjd, int value);

void ADXSJD_TermSupply(AdxSjdObj *sjd);

void ADXSJD_Start(AdxSjdObj *sjd);

void ADXSJD_Stop(AdxSjdObj *sjd);

void adxsjd_decode_prep(AdxSjdObj *sjd);

short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap);

void adxsjd_decexec_start(AdxSjdObj *sjd);

void adxsjd_decexec_end(AdxSjdObj *sjd);

void adxsjd_decexec_extra(AdxSjdObj *sjd);

void adxsjd_decode_exec(AdxSjdObj *sjd);

void adxsjd_insert_proc(AdxSjdObj *sjd);
void adxsjd_discard_proc(AdxSjdObj *sjd);

void ADXSJD_ExecHndl(AdxSjdObj *sjd);

void adxsjd_insert_proc(AdxSjdObj *sjd);

void adxsjd_discard_proc(AdxSjdObj *sjd);

void ADXSJD_ExecServer(void);

int ADXSJD_GetDecDtLen(AdxSjdObj *sjd);

int ADXSJD_GetDecNumSmpl(AdxSjdObj *sjd);

void ADXSJD_EntryDecFunc(AdxSjdObj *sjd, void (*func)(void *context, int count, int bytes), void *context);

void ADXSJD_SetDecPos(AdxSjdObj *sjd, int value);

int ADXSJD_GetDecPos(AdxSjdObj *sjd);

void ADXSJD_SetLnkSw(AdxSjdObj *sjd, int value);

int ADXSJD_GetLnkSw(AdxSjdObj *sjd);

void ADXSJD_SetExtString(AdxSjdObj *sjd, const char *text);

void ADXSJD_SetDefExtString(const char *text);

void ADXSJD_ResetDefFmt(AdxSjdObj *sjd);

int ADXSJD_AdjustSmpl(AdxSjdObj *sjd, int amount);

void ADXSJD_EntryFltFunc(AdxSjdObj *sjd, void (*func)(void *context, int ch, char *data, int len), void *context);

void ADXSJD_EntryTrapFunc(AdxSjdObj *sjd, void (*func)(void *context), void *context);

void ADXSJD_SetTrapNumSmpl(AdxSjdObj *sjd, int value);

int ADXSJD_GetTrapNumSmpl(AdxSjdObj *sjd);

void ADXSJD_SetTrapCnt(AdxSjdObj *sjd, int value);

int ADXSJD_GetTrapCnt(AdxSjdObj *sjd);

void ADXSJD_SetTrapDtLen(AdxSjdObj *sjd, int value);

int ADXSJD_GetTrapDtLen(AdxSjdObj *sjd);

int ADXSJD_GetFormat(AdxSjdObj *sjd);

int ADXSJD_GetSfreq(AdxSjdObj *sjd);


// src: DW4 src/cri/adxsjd.c ADXSJD_GetNumChan
int ADXSJD_GetNumChan(AdxSjdObj *sjd) {
    return ADXB_GetNumChan(sjd->adxb);
}


// src: DW4 src/cri/adxsjd.c ADXSJD_GetOutBps
int ADXSJD_GetOutBps(AdxSjdObj *sjd) {
    return ADXB_GetOutBps(sjd->adxb);
}

int ADXSJD_GetBlkSmpl(AdxSjdObj *sjd);

int ADXSJD_GetBlkLen(AdxSjdObj *sjd);

int ADXSJD_GetTotalNumSmpl(AdxSjdObj *sjd);

int ADXSJD_GetCof(AdxSjdObj *sjd);

int ADXSJD_GetNumLoop(AdxSjdObj *sjd);

int ADXSJD_GetLpInsNsmpl(AdxSjdObj *sjd);

int ADXSJD_GetLpStartPos(AdxSjdObj *sjd);

int ADXSJD_GetLpStartOfst(AdxSjdObj *sjd);

int ADXSJD_GetLpEndPos(AdxSjdObj *sjd);

int ADXSJD_GetLpEndOfst(AdxSjdObj *sjd);

int ADXSJD_GetAinfLen(AdxSjdObj *sjd);

short ADXSJD_GetDefOutVol(AdxSjdObj *sjd);

short ADXSJD_GetDefPan(AdxSjdObj *sjd, int arg);

char *ADXSJD_GetDataId(AdxSjdObj *sjd);

int ADXSJD_GetHdrLen(AdxSjdObj *sjd);

int ADXSJD_GetFmtBps(AdxSjdObj *sjd);

char *ADXSJD_GetSpsdInfo(AdxSjdObj *sjd);

void ADXSJD_TakeSnapshot(AdxSjdObj *sjd);

void ADXSJD_RestoreSnapshot(AdxSjdObj *sjd);
