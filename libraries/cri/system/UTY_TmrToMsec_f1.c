// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > system > UTY_TmrToMsec_f1.c */
/* CRI utilities: timer ticks in milliseconds.
   From a matched decomp.me scratch (decomp.me/scratch/Ijdtu).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef long int Sint64;

extern Sint64 utytmr_unit;      /* ticks in a second */

/* Turns a count of CRI's clock into thousandths of a second.
   Name: CRI's, from Monster Hunter's symbol list. No code calls it by name.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME Ijdtu.c UTY_TmrToMsec
Sint64 UTY_TmrToMsec(Sint64 tmr) {
    return (tmr * 1000) / utytmr_unit;
}
