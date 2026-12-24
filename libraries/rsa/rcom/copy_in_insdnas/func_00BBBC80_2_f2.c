// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BBBC80_2_f2.c */
/* insdnas: turns a selection word into its transform schedule. File 2's insdnas copy of netdnas's func_0073AE28.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* A thin wrapper around wordTransformSchedule; what that does has not been worked out yet.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_006D7AB8(s32 selection) {
    return wordTransformSchedule(selection);
}
