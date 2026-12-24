// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001419B0.gcc.c */
/* CRI ADX decoder (ADXB): what the sound's header said.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_00141A20 ADXB_GetBlkLen
#define func_00141A28 ADXB_GetTotalNumSmpl
#define func_00141A30 ADXB_GetCof
#define func_00141A38 ADXB_GetLpInsNsmpl
#define func_00141A40 ADXB_GetNumLoop
#define func_00141A48 ADXB_GetLpStartPos
#define func_00141A50 ADXB_GetLpStartOfst
#define func_00141A68 ADXB_GetLpEndPos
#define func_00141A70 ADXB_GetLpEndOfst
#include "cri/adxb_ob.h" /* Outbreak's layout */

/* Gives the size in bytes of one block of an ADX sound. (ADX is CRI's compressed sound format; the game's music and
   voices use it.)
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A20
int func_00141A20(AdxbObj *adxb) {
    return adxb->blklen;
}

/* Gives how many sound values an ADX sound has in all.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28
int func_00141A28(AdxbObj *adxb) {
    return adxb->total_nsmpl;
}

/* Gives the frequency setting an ADX sound was packed with, which its unpacking formula needs.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A30
int func_00141A30(AdxbObj *adxb) {
    return adxb->cof;
}

/* Gives how many sound values were added in front of an ADX sound's loop.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A38
int func_00141A38(AdxbObj *adxb) {
    return adxb->lp_ins_nsmpl;
}

/* Gives how many loops an ADX sound has.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A40
int func_00141A40(AdxbObj *adxb) {
    return adxb->nloop;
}

/* Gives where an ADX sound's loop starts, in sound values.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48
int func_00141A48(AdxbObj *adxb) {
    return adxb->lp_spos;
}

/* Gives where an ADX sound's loop starts, in bytes; 0 without a record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A50
int func_00141A50(AdxbObj *adxb) {
    if (adxb != 0) {
        return adxb->lp_sofst;
    }
    return 0;
}

/* Gives where an ADX sound's loop ends, in sound values.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68
int func_00141A68(AdxbObj *adxb) {
    return adxb->lp_epos;
}

/* Gives where an ADX sound's loop ends, in bytes.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A70
int func_00141A70(AdxbObj *adxb) {
    return adxb->lp_eofst;
}
