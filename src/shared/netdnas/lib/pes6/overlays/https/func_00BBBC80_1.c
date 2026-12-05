// cc: ee-gcc2.96 -O2 -G0
/* netdnas: turns a selection word into its transform schedule. */

#include "netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_00729190(s32 selection) {
    return wordTransformSchedule(selection);
}
