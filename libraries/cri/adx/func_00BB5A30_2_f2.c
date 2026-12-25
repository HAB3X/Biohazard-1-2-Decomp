// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00BB5A30_2_f2.c */
/* CRI ADX stream decoder: samples put in before a loop.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   loop is a stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

int ADXB_GetLpInsNsmpl(AdxbObj *adxb);

/* Gives how many silent sound values were put in front of the sound so its loop starts on a block boundary.
   likely: ADXSJD_GetLpInsNsmpl (high; passes on to ADXB_GetLpInsNsmpl, as its neighbours do)
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BB5A30.c func_00BB5A30 (the same bytes as this function, under the donor's name)
int func_0012D510(AdxSjdObj *sjd) {
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}
