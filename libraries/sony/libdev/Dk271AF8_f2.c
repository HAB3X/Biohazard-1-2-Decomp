// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > Dk271AF8_f2.c */
/* Sony's device library (libdev), File 2's own copies of some of Dk271AF8.c's debugging aids: VU0's "D" and "T"
   stops, and pausing, carrying on and feeding the two VIFs. The code is the same as there.
   From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission):
   src/Dk271AF8.cpp.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceDevVu0PutDBit func_00101F00
#define sceDevVu0PutTBit func_00101F30

#include "sdk/common_2.h"
#include "sdk/libdev/libdev_internal.h"

/* VU0's control settings, read and written in the plain "cfc2"/"ctc2" spelling of Bokura's code. */
#define CFC2(r, vi) asm volatile("cfc2 %0, $" #vi : "=r"(r))
#define CTC2(r, vi) asm volatile("ctc2 %0, $" #vi : : "r"(r))

int classify_VIF0_status(void);
int classify_VIF1_status(void);

/* Lets VU0's program stop at its "D" marks, or stops it doing so. In: 1 for on, anything else for off.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D48
void sceDevVu0PutDBit(s32 on) {
    u32 r;

    CFC2(r, vi28);
    if (on == 1) r |= VU0_D_STOPS_ON;
    else r &= ~VU0_D_STOPS_ON;
    CTC2(r, vi28);
}

/* Lets VU0's program stop at its "T" marks, or stops it doing so. In: 1 for on, anything else for off.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00271D78
void sceDevVu0PutTBit(s32 on) {
    u32 r;

    CFC2(r, vi28);
    if (on == 1) r |= VU0_T_STOPS_ON;
    else r &= ~VU0_T_STOPS_ON;
    CTC2(r, vi28);
}

/* Halts VIF0 (the unit in front of VU0). In: 0 to halt at once, 1 to halt after the piece it is on. Out: 1 when
   asked to halt, 0 when it was idle or stopped already.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272680
int sceDevVif0Pause(int mode) {
    int s = classify_VIF0_status();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_FORCE_BREAK;
    else if (mode == 1) LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_STOP;
    return 1;
}

/* Lets VIF0 carry on after a halt. Out: 1 when it was stopped and now carries on, 0 otherwise.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002726E8
int sceDevVif0Continue(void) {
    if (classify_VIF0_status() != 1) return 0;
    LIBDEV_REG32(VIF0_FBRST) = VIF_FBRST_CARRY_ON;
    return 1;
}

/* Pushes data into VIF0's line of waiting data, 16 bytes at a time. In: the data, and how many 16-byte pieces.
   Out: how many it pushed: always all of them (see the @bug).
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272928
int sceDevVif0PutFifo(LibdevUint128 *p, int n) {
    int i = 0;
    while (n--) {
        /* @bug: VIF1's "line full" bit. VIF0's line is shorter and never sets it, so this never stops the push. */
        if (LIBDEV_REG32(VIF0_STAT) & VIF_STAT_FIFO_FULL) return i;
        *(volatile LibdevUint128 *)VIF0_FIFO = *p++;
        i++;
    }
    return i;
}

/* Halts VIF1 (the unit in front of VU1). In: 0 to halt at once, 1 to halt after the piece it is on. Out: 1 when
   asked to halt, 0 when it was idle or stopped already.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_002729B0
int sceDevVif1Pause(int mode) {
    int s = classify_VIF1_status();
    if (s == 0) return 0;
    if (s == 1) return 0;
    if (mode == 0) LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_FORCE_BREAK;
    else if (mode == 1) LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_STOP;
    return 1;
}

/* Lets VIF1 carry on after a halt. Out: 1 when it was stopped and now carries on, 0 otherwise.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A18
int sceDevVif1Continue(void) {
    if (classify_VIF1_status() != 1) return 0;
    LIBDEV_REG32(VIF1_FBRST) = VIF_FBRST_CARRY_ON;
    return 1;
}

/* Pushes data into VIF1's line of waiting data, 16 bytes at a time, until the line is full. In: the data, and how
   many 16-byte pieces. Out: how many it pushed.
   Games: File 2 only.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272CB0
int sceDevVif1PutFifo(LibdevUint128 *p, int n) {
    int i = 0;
    while (n--) {
        if (LIBDEV_REG32(VIF1_STAT) & VIF_STAT_FIFO_FULL) return i;
        *(volatile LibdevUint128 *)VIF1_FIFO = *p++;
        i++;
    }
    return i;
}
