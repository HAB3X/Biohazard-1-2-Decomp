// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_scan2.c */
/* CRI ADX player: the pan and the balance.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a channel is one track of a sound, such as the left or the right; the sound player (ADXT) plays one
   sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXRNA_GetOutBalance func_0012C5D0
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/adxrna.h"

extern char E02080825_ADXT_SetOutPan_parameter_error[];
extern char E8101208_ADXT_SetOutPan_parameter_error[];
extern char E02080870_ADXT_SetOutBalance_parameter_error[];

/* Sets how far left or right one of a sound player's channels plays. In: `adxt`; `ch`, the channel; `pan`, -15
   (left) to 15 (right). A missing player is reported as an error, as is a channel the sound player does not have.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetOutPan
void ADXT_SetOutPan(AdxtObj *adxt, int ch, int pan) {
    int defpan;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080825_ADXT_SetOutPan_parameter_error);
        return;
    }
    defpan = ADXSJD_GetDefPan(adxt->sjd, ch);
    if (defpan == -128) {
        defpan = 0;
    }
    adxt->outpan[ch] = defpan + pan; /* @bug: written before ch is checked */
    if (ch < adxt->maxnch) {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    } else {
        ADXERR_CallErrFunc1(E8101208_ADXT_SetOutPan_parameter_error);
    }
}

/* Passes a left-right balance on to a sound player's sound output and keeps what that reports back, which on this
   console is always 0. A missing player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetOutBalance
void ADXT_SetOutBalance(AdxtObj *adxt, int balance) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080870_ADXT_SetOutBalance_parameter_error);
        return;
    }
    ADXRNA_SetOutBalance(adxt->rna, balance);
    adxt->outbalance = ADXRNA_GetOutBalance(adxt->rna);
}
