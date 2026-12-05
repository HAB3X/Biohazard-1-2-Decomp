// cc: ee-gcc2.96 -O2 -G0
/* insdnas: turns a selection word into its transform schedule. File 2's insdnas copy of netdnas's func_00729190. */

#include "netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_006CFF78(s32 selection) {
    return wordTransformSchedule(selection);
}
