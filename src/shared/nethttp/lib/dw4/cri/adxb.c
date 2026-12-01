// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/adxb.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/skg.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern void (*adxb_ahx_setextfunc)(void *ahx, unsigned short *keys);
extern void (*adxb_pl2_exec_func)(AdxbObj *obj, int v, short *src, short *dst);
extern void (*adxb_pl2_reset_func)(AdxbObj *obj);
extern unsigned short adxb_key0;
extern unsigned short adxb_key1;
extern unsigned short adxb_key2;
extern AdxbObj adxb_obj[16];

void ADXB_Destroy(AdxbObj *p);
void ADXB_EvokeDecode(AdxbObj *d);
int adxb_get_key(AdxbObj *adx, unsigned char ver, unsigned char type, int name,
                 unsigned short *k0, unsigned short *k1, unsigned short *k2);
void adxb_dec_cb_proc(AdxbObj *obj);

void ADXB_Init(void);

void ADXB_Finish(void);

short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest);

void adxb_DefAddWr(void *adxb, int a, int b);

AdxbObj *ADXB_Create(int maxnch, short *pcmbuf, int pcmbsize, int pcmbdist);

void ADXB_Destroy(AdxbObj *rec);

int ADXB_DecodeHeaderAdx(AdxbObj *obj, unsigned char *hdr, int size);

void ADXB_ResetDefFmt(AdxbObj *obj);

void ADXB_SetDefPrm(AdxbObj *block);

#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))
int ADXB_DecodeHeader(AdxbObj *dec, unsigned char *hdr, int size);

void ADXB_EntryGetWrFunc(AdxbObj *obj, AdxbGetWrFunc cb, void *arg);

void ADXB_EntryAddWrFunc(AdxbObj *obj, AdxbAddWrFunc cb, void *arg);

short *ADXB_GetPcmBuf(AdxbObj *obj);

int ADXB_GetFormat(AdxbObj *obj);

int ADXB_GetSfreq(AdxbObj *obj);

int ADXB_GetNumChan(AdxbObj *obj);

int ADXB_GetFmtBps(AdxbObj *obj);

int ADXB_GetOutBps(AdxbObj *block);


// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int ADXB_GetBlkSmpl(AdxbObj *obj) __asm__("SSL_SESSION_get_master_key_length");
int ADXB_GetBlkSmpl(AdxbObj *obj) {
    return obj->blknsmpl;
}

int ADXB_GetBlkLen(AdxbObj *obj);

int ADXB_GetTotalNumSmpl(AdxbObj *obj);

int ADXB_GetCof(AdxbObj *obj);

int ADXB_GetLpInsNsmpl(AdxbObj *obj);

int ADXB_GetNumLoop(AdxbObj *obj);

int ADXB_GetLpStartPos(AdxbObj *obj);

int ADXB_GetLpStartOfst(AdxbObj *obj);

int ADXB_GetLpEndPos(AdxbObj *obj);


// src: DW4 src/cri/adxb.c ADXB_GetLpEndOfst
int ADXB_GetLpEndOfst(AdxbObj *obj) __asm__("EVP_MD_block_size");
int ADXB_GetLpEndOfst(AdxbObj *obj) {
    return obj->lp_eofst;
}

int ADXB_GetAinfLen(AdxbObj *obj);

short ADXB_GetDefOutVol(AdxbObj *obj);

short ADXB_GetDefPan(AdxbObj *adxb, int ch);

char *ADXB_GetDataId(AdxbObj *obj);

void ADXB_TakeSnapshot(AdxbObj *obj);

void ADXB_RestoreSnapshot(AdxbObj *rec);

void ADXB_SetExtString(AdxbObj *block, const char *text);

void ADXB_SetDefExtString(const char *text);

int adxb_get_key(AdxbObj *adx, unsigned char ver, unsigned char type, int name,
                 unsigned short *k0, unsigned short *k1, unsigned short *k2);


// src: DW4 src/cri/adxb.c ADXB_GetStat
int ADXB_GetStat(AdxbObj *obj) __asm__("EVP_MD_pkey_type");
int ADXB_GetStat(AdxbObj *obj) {
    return obj->stat;
}

void ADXB_EntryData(AdxbObj *block, char *buffer, int bytes);

void ADXB_Start(AdxbObj *obj);

void ADXB_Stop(AdxbObj *rec);

void ADXB_Reset(AdxbObj *obj);


// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
int ADXB_GetDecDtLen(AdxbObj *obj) __asm__("SSL_SESSION_get_peer_certificate");
int ADXB_GetDecDtLen(AdxbObj *obj) {
    return obj->ndeclen;
}

int ADXB_GetDecNumSmpl(AdxbObj *obj);

void ADXB_EntryDecFunc(AdxbObj *obj, void (*cb)(void *context, int count, int bytes), void *context);


// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj) __asm__("EVP_MD_size");
AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj) {
    return obj->xpd;
}

void ADXB_EvokeExpandMono(AdxbObj *obj, int n);

void ADXB_EvokeExpandSte(AdxbObj *obj, int n);

void ADXB_EvokeExpandPl2(AdxbObj *obj, int n);

void ADXB_EvokeDecode(AdxbObj *obj);

void memcpy2(short *dst, short *src, int count);

void ADXB_CopyExtraBufSte(short *buffer, int offset, int second, int count);

void ADXB_CopyExtraBufMono(short *buffer, int offset, int unused, int count);

void ADXB_EndDecode(AdxbObj *d);

void ADXB_ExecOneAdx(AdxbObj *w);

void ADXB_ExecHndl(AdxbObj *v);

void adxb_dec_cb_proc(AdxbObj *block);

void ADXB_ExecServer(void);
