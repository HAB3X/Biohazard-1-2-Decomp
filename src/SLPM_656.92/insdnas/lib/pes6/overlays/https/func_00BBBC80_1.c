// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/https/word_transform_schedule.h"

// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_006CFF78(s32 selection) {
    return wordTransformSchedule(selection);
}
