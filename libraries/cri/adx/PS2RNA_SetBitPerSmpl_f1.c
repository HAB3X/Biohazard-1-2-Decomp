// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 1 ONLY | libraries > cri > adx > PS2RNA_SetBitPerSmpl_f1.c */
/* CRI PS2RNA sound output: the sample size.
   From a matched decomp.me scratch (decomp.me/scratch/sK107).
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef signed int Sint32;
typedef struct ADXRNA_OBJ *ADXRNA;

extern char D_0021F560[];

void scePrintf(const char *fmt, ...);

/* Would set how many bits each sound value has (a bit is one on-off value; 16 bits hold a number from 0 to 65,535).
   ADXRNA_SetBitPerSmpl passes it on when a sound starts. This output handles only 16; anything else is reported for
   developers as not supported.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME sK107.c PS2RNA_SetBitPerSmpl
void PS2RNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps) {
    if (bps != 16) {
        scePrintf(D_0021F560 /* "PS2RNA_SetBitPerSmpl: not support %d bps\n" */, bps);
    }
}
