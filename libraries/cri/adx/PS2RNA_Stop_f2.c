// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > PS2RNA_Stop_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/9gKuN): 9gKuN.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;

typedef struct ps2rna_obj *PS2RNA;

void PS2RNA_SetPlaySw(PS2RNA rna, Sint32 sw);
void PS2RNA_SetTransSw(PS2RNA rna, Sint32 sw);

/* Stops a sound output: both the carrying of sound across and the playing. ADXRNA_Stop runs it when a sound player
   stops.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME 9gKuN.c PS2RNA_Stop
void PS2RNA_Stop(PS2RNA rna)  {
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_SetPlaySw(rna, 0);
}
