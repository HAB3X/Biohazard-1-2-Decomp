// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001419B0.gcc.c */
/* CRI ADX decoder (ADXB): what the sound's header said.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

/* Gives the size in bytes of one block of an ADX sound. (ADX is CRI's compressed sound format; the game's music and
   voices use it.)
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A20 (the same bytes as this function, under the donor's name)
int ADXB_GetBlkLen(AdxbObj *adxb) {
    return adxb->blklen;
}

/* Gives how many sound values an ADX sound has in all.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28 (the same bytes as this function, under the donor's name)
int ADXB_GetTotalNumSmpl(AdxbObj *adxb) {
    return adxb->total_nsmpl;
}

/* Gives the frequency setting an ADX sound was packed with, which its unpacking formula needs.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A30 (the same bytes as this function, under the donor's name)
int ADXB_GetCof(AdxbObj *adxb) {
    return adxb->cof;
}

/* Gives how many sound values were added in front of an ADX sound's loop.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A38 (the same bytes as this function, under the donor's name)
int ADXB_GetLpInsNsmpl(AdxbObj *adxb) {
    return adxb->lp_ins_nsmpl;
}

/* Gives how many loops an ADX sound has.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A40 (the same bytes as this function, under the donor's name)
int ADXB_GetNumLoop(AdxbObj *adxb) {
    return adxb->nloop;
}

/* Gives where an ADX sound's loop starts, in sound values.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48 (the same bytes as this function, under the donor's name)
int ADXB_GetLpStartPos(AdxbObj *adxb) {
    return adxb->lp_spos;
}

/* Gives where an ADX sound's loop starts, in bytes; 0 without a record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A50 (the same bytes as this function, under the donor's name)
int ADXB_GetLpStartOfst(AdxbObj *adxb) {
    if (adxb != 0) {
        return adxb->lp_sofst;
    }
    return 0;
}

/* Gives where an ADX sound's loop ends, in sound values.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68 (the same bytes as this function, under the donor's name)
int ADXB_GetLpEndPos(AdxbObj *adxb) {
    return adxb->lp_epos;
}

/* Gives where an ADX sound's loop ends, in bytes.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A70 (the same bytes as this function, under the donor's name)
int ADXB_GetLpEndOfst(AdxbObj *adxb) {
    return adxb->lp_eofst;
}
