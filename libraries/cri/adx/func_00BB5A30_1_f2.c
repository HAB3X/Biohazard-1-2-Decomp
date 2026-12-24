// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00BB5A30_1_f2.c */
/* CRI ADX stream decoder: the filter setting.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

int ADXB_GetCof(AdxbObj *adxb);

/* Gives the frequency setting from the sound's header.
   likely: ADXSJD_GetCof (high; passes on to ADXB_GetCof, as its neighbours do)
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BB5A30.c func_00BB5A30 (the same bytes as this function, under the donor's name)
int func_0012D4E0(AdxSjdObj *sjd) {
    return ADXB_GetCof(sjd->adxb);
}
