// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxt_f2.c */
/* CRI ADX player: what it plays, its volume and its loops.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   header is the short description at the front of a sound file (its rate, channels, loop points and so on); the decoder
   (unpacker) turns packed sound data back into sound values; a loop is a stretch of a sound that plays again and again,
   as music does; the sound player (ADXT) plays one sound from its start to its end; a scrambled sound needs its key
   text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXSJD_GetFmtBps func_0012D6D8
#define ADXT_GetFmtBps func_001322A8
#define ADXT_GetHdrLen func_00132258
#define E02080818_ADXT_GetDecNumSmpl_parameter_error D_00223D98
#define E02080821_ADXT_GetFmtBps_parameter_error D_002238D8
#define E02080822_ADXT_GetHdrLen_parameter_error D_002238A8
#define E02080824_ADXT_GetOutVol_parameter_error D_00223A28
#define E02080828_ADXT_SetLpFlg_parameter_error D_00223C70
#define E02080829_ADXT_GetLpCnt_parameter_error D_00223C40
#define E02080860_ADXT_SetKeyString_parameter_error D_00223DC8
#define E02080871_ADXT_GetOutBalance_parameter_error D_002239C8
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080822_ADXT_GetHdrLen_parameter_error[];
extern char E02080821_ADXT_GetFmtBps_parameter_error[];
extern char E02080871_ADXT_GetOutBalance_parameter_error[];
extern char E02080824_ADXT_GetOutVol_parameter_error[];
extern char E02080829_ADXT_GetLpCnt_parameter_error[];
extern char E02080828_ADXT_SetLpFlg_parameter_error[];
extern char E02080818_ADXT_GetDecNumSmpl_parameter_error[];
extern char E02080860_ADXT_SetKeyString_parameter_error[];

/* Gives the length of the sound's header; 0 before it has been read; -1 with an error report when no player is
   given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetHdrLen
int ADXT_GetHdrLen(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080822_ADXT_GetHdrLen_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetHdrLen(adxt->sjd);
    }
    return 0;
}

/* Gives how many bits each sound value has in the packed sound; 0 before the header has been read; -1 with an error
   report when no player is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetFmtBps
int ADXT_GetFmtBps(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080821_ADXT_GetFmtBps_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetFmtBps(adxt->sjd);
    }
    return 0;
}

/* Gives a sound player's left-right balance; 0 with an error report when no player is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutBalance
int ADXT_GetOutBalance(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080871_ADXT_GetOutBalance_parameter_error);
        return 0;
    }
    return adxt->outbalance;
}

/* Gives a sound player's volume; 0 with an error report when no player is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutVol
int ADXT_GetOutVol(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080824_ADXT_GetOutVol_parameter_error);
        return 0;
    }
    return adxt->outvol;
}

/* Gives how many times a sound player's sound has looped; -1 with an error report when no player is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetLpCnt
int ADXT_GetLpCnt(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080829_ADXT_GetLpCnt_parameter_error);
        return -1;
    }
    return adxt->lpcnt;
}

/* Switches a sound player's looping on or off. With it off, a sound with a loop plays through once and ends. A missing
   player is reported as an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetLpFlg
void ADXT_SetLpFlg(AdxtObj *adxt, int flg) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080828_ADXT_SetLpFlg_parameter_error);
        return;
    }
    adxt->lpflg = flg;
}

/* Gives how many sound values a sound player has unpacked so far; -1 with an error report when no player is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDecNumSmpl
int ADXT_GetDecNumSmpl(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080818_ADXT_GetDecNumSmpl_parameter_error);
        return -1;
    }
    return ADXSJD_GetDecNumSmpl(adxt->sjd);
}

/* Sets the key text for a sound player's scrambled sound. A missing player is reported as an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetKeyString
void ADXT_SetKeyString(AdxtObj *adxt, char *str) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080860_ADXT_SetKeyString_parameter_error);
        return;
    }
    ADXSJD_SetExtString(adxt->sjd, str);
}
