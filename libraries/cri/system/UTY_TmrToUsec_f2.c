// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > system > UTY_TmrToUsec_f2.c */
/* CRI utilities: timer ticks in microseconds.
   From a matched decomp.me scratch (decomp.me/scratch/XLklB).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef long int Sint64;

extern Sint64 utytmr_unit;      /* ticks in a second */

/* Turns a count of CRI's clock into millionths of a second.
   Name: CRI's, from Monster Hunter's symbol list. No code calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME XLklB.c UTY_TmrToUsec
Sint64 UTY_TmrToUsec(Sint64 tmr) {
    return (tmr * 1000000) / utytmr_unit;
}
