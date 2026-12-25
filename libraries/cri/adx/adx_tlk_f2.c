// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* FILE 2 ONLY | libraries > cri > adx > adx_tlk_f2.c */
/* CRI ADX player: counting corrections of the time.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_tlk.c.
   Words used here: the sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/adx_amp.h"

extern Sint32 adxt_time_adjust_cnt;

/* Counts a correction of a sound player's playing time. A developers' counter.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c adxt_time_adjust_trap
void adxt_time_adjust_trap(void) {
    adxt_time_adjust_cnt += 1;
}
