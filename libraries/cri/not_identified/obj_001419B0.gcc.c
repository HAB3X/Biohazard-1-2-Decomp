// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001419B0.gcc.c */
/* CRI ADX decoder (ADXB): what the sound's header said. (ADX is CRI's compressed sound format; the game's music and
   voices use it.) The ADX stream code (adxsjd.c) asks these while it unpacks a sound, for example to know where the
   music's loop starts and ends so it can play it round again.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

/* Gives the size in bytes of one block of an ADX sound (the sound is packed in equal blocks, each unpacked on its own).
   Runs while the game plays ADX music or voices, when the ADX stream code asks (ADXSJD_GetBlkLen).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A20 (the same bytes as this function, under the donor's name)
int ADXB_GetBlkLen(AdxbObj *adxb) {
    return adxb->blklen;
}

/* Gives how many sound values an ADX sound has in all. Runs while the game plays ADX music or voices, as the ADX stream
   code unpacks the sound (adxsjd_decexec_end, ADXSJD_GetTotalNumSmpl).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28 (the same bytes as this function, under the donor's name)
int ADXB_GetTotalNumSmpl(AdxbObj *adxb) {
    return adxb->total_nsmpl;
}

/* Gives the filter setting an ADX sound was packed with: the "cutoff frequency", in Hz (vibrations a second), the pitch
   above which the packer dropped sound. Unpacking uses the same setting to rebuild the sound. Runs while the game plays
   ADX music or voices, when the ADX stream code asks (ADXSJD_GetCof).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A30 (the same bytes as this function, under the donor's name)
int ADXB_GetCof(AdxbObj *adxb) {
    return adxb->cof;
}

/* Gives how many sound values (samples) were added in front of an ADX sound's loop when it was packed, so the loop
   starts on a block boundary. Runs while the game plays looping ADX music (ADXSJD_GetLpInsNsmpl).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A38 (the same bytes as this function, under the donor's name)
int ADXB_GetLpInsNsmpl(AdxbObj *adxb) {
    return adxb->lp_ins_nsmpl;
}

/* Gives how many loops an ADX sound has. Runs while the game plays ADX music, when the ADX stream code asks
   (ADXSJD_GetNumLoop).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A40 (the same bytes as this function, under the donor's name)
int ADXB_GetNumLoop(AdxbObj *adxb) {
    return adxb->nloop;
}

/* Gives where an ADX sound's loop starts, in sound values. Runs while the game plays looping ADX music
   (ADXSJD_GetLpStartPos).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48 (the same bytes as this function, under the donor's name)
int ADXB_GetLpStartPos(AdxbObj *adxb) {
    return adxb->lp_spos;
}

/* Gives where an ADX sound's loop starts, in bytes; 0 when no decoder is given (`adxb` is 0). Runs while the game plays
   looping ADX music (ADXSJD_GetLpStartOfst).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A50 (the same bytes as this function, under the donor's name)
int ADXB_GetLpStartOfst(AdxbObj *adxb) {
    if (adxb != 0) {
        return adxb->lp_sofst;
    }
    return 0;
}

/* Gives where an ADX sound's loop ends, in sound values. Runs while the game plays looping ADX music
   (ADXSJD_GetLpEndPos).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68 (the same bytes as this function, under the donor's name)
int ADXB_GetLpEndPos(AdxbObj *adxb) {
    return adxb->lp_epos;
}

/* Gives where an ADX sound's loop ends, in bytes. Runs while the game plays looping ADX music (ADXSJD_GetLpEndOfst).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A70 (the same bytes as this function, under the donor's name)
int ADXB_GetLpEndOfst(AdxbObj *adxb) {
    return adxb->lp_eofst;
}
