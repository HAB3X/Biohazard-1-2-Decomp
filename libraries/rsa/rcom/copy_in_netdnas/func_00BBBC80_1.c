// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBBC80_1.c */
/* netdnas: turns a selection word into its transform schedule.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_00729190(s32 selection) {
    return wordTransformSchedule(selection);
}
