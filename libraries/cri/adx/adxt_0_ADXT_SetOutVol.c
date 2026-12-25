// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetOutVol.c */
/* CRI ADX player: the volume.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxrna.h"

extern char E02080823_ADXT_SetOutVol_parameter_error[];

/* Sets a sound player's volume. The game's sound code calls it every frame (30 a second) while it fades a music or
   voice stream, and when the volume options change; the movie player's sound part calls it too. The value is added to
   the volume the sound's own header (the description at the front of the sound file) asks for. In: `adxt`, the sound
   player; `vol`, the volume in tenths of a decibel (0 is full volume; -100 is 10 decibels quieter). A missing player is
   reported as an error.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetOutVol
void ADXT_SetOutVol(AdxtObj *adxt, int vol) {
    Ps2Rna *rna;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080823_ADXT_SetOutVol_parameter_error);
        return;
    }
    adxt->outvol = vol;
    rna = adxt->rna;
    ADXRNA_SetOutVol(rna, adxt->outvol + ADXSJD_GetDefOutVol(adxt->sjd));
}
