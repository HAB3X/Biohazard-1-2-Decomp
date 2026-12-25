// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > PS2RNA_SetBitPerSmpl_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/sK107): sK107.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;

typedef struct ps2rna_obj *PS2RNA;

void scePrintf(const char *fmt, ...);

extern char D_0021F560[];

/* Would set how many bits each sound value has (a bit is one on-off value; 16 bits hold a number from 0 to 65,535).
   ADXRNA_SetBitPerSmpl passes it on when a sound starts. This output handles only 16; anything else is reported for
   developers as not supported.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME sK107.c PS2RNA_SetBitPerSmpl
void PS2RNA_SetBitPerSmpl(PS2RNA rna, Sint32 bps)  {
    if (bps != 16) {
        /* @bug: bps is not passed to the format's %d. */
        scePrintf(D_0021F560 /* "PS2RNA_SetBitPerSmpl: not support %d bps\n" */);
    }
}
