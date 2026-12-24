// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > obj_001498E0.gcc.c */
/* CRI ADX stream decoder (ADXSJD): its state, its stream joints and its sample limit.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001498E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0013F870 ADXB_SetAc3InSj
#define func_0013F8A0 ADXB_SetAc3DecSmpl
#define func_0013FA58 ADXB_SetAhxInSj
#define func_0013FA88 ADXB_SetAhxDecSmpl
#define func_00149940 ADXSJD_GetStat
#define func_00149948 ADXSJD_SetInSj
#define func_00149988 ADXSJD_SetOutSj
#define func_00149998 ADXSJD_SetMaxDecSmpl
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Gives a sound decoder's state: stopped, reading the header, unpacking or finished.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149940
char func_00149940(AdxSjdObj *sjd) {
    return sjd->stat;
}

/* Sets the pipe a sound decoder takes its packed data from, in its AHX and AC-3 parts too.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149948
void func_00149948(AdxSjdObj *sjd, SfdSj *sji) {
    sjd->sji = sji;
    func_0013FA58(sjd->adxb, sji);
    func_0013F870(sjd->adxb, sji);
}

/* Sets the pipe that receives one channel's unpacked sound.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149988
void func_00149988(AdxSjdObj *sjd, int ch, SfdSj *sjo) {
    sjd->sjo[ch] = sjo;
}

/* Sets the most sound values a decoder unpacks in one round, in its AHX and AC-3 parts too.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149998
void func_00149998(AdxSjdObj *sjd, int nsmpl) {
    sjd->maxdecsmpl = nsmpl;
    func_0013FA88(sjd->adxb, nsmpl);
    func_0013F8A0(sjd->adxb, nsmpl);
}
