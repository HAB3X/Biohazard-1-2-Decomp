// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBBC80_1.c */
/* netdnas: turns a selection word into its transform schedule.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* A thin wrapper around wordTransformSchedule; what that does has not been worked out yet.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_00729190(s32 selection) {
    return wordTransformSchedule(selection);
}
