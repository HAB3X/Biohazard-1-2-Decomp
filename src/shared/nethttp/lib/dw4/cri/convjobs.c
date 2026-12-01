// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/convjobs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/adxpd.h"
#include "dw4/string.h"
#include "dw4/cri/adxdcd.h"

extern int adxpd_odd_block_error;
extern AdxPdObj adxpd_obj[ADXPD_MAX_OBJ];

void ADXPD_Init(void);

void ADXPD_Finish(void);

AdxPdObj *ADXPD_Create(void);

void ADXPD_SetCoef(AdxPdObj *pd, int sfreq, int cutoff);

void ADXPD_SetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2);

void ADXPD_GetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2);

void ADXPD_SetExtPrm(AdxPdObj *pd, short seed, short mul, short add);

void ADXPD_GetExtPrm(AdxPdObj *pd, unsigned short *seed, unsigned short *mul, unsigned short *add);

void ADXPD_Destroy(AdxPdObj *pd);

void ADXPD_SetMode(AdxPdObj *pd, int mode);


// src: DW4 src/cri/convjobs.c ADXPD_GetStat
int ADXPD_GetStat(AdxPdObj *pd) __asm__("SSL_get_rbio");
int ADXPD_GetStat(AdxPdObj *pd) {
    return pd->stat;
}

int ADXPD_EntryMono(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obufl, short *obufr);

int ADXPD_EntrySte(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obufl, short *obufr);

int ADXPD_EntryPl2(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obufl, short *obufr);

void ADXPD_Start(AdxPdObj *pd);

void ADXPD_Stop(AdxPdObj *pd);

void ADXPD_Reset(AdxPdObj *pd);


// src: DW4 src/cri/convjobs.c ADXPD_GetNumBlk
int ADXPD_GetNumBlk(AdxPdObj *pd) __asm__("SSL_get_wbio");
int ADXPD_GetNumBlk(AdxPdObj *pd) {
    return pd->nblk_decoded;
}

void adxpd_error(void);

void ADXPD_ExecHndl(AdxPdObj *pd);

void ADXPD_ExecServer(void);
