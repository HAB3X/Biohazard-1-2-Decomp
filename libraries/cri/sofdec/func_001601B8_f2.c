// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 2 ONLY | libraries > cri > sofdec > func_001601B8_f2.c */
/* CRI Sofdec player: the sound volume.
   From a matched decomp.me scratch (decomp.me/scratch/QxXsS).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define MWSFRNA_GetOutVol func_0015F468

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;

extern char D_00227F68[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
Sint32 MWSFRNA_GetOutVol(MWPLY mwply);

/* Gives the volume of a movie's sound, in tenths of a decibel as the sound player counts it (0 is full volume, below
   0 is quieter). 0 with an error report for an invalid player. It sits in the player's table of functions
   (mwsfd_if), but no code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME QxXsS.c mwPlyGetAdxtHn (the same bytes as this function, under the donor's name)
Sint32 mwSfdGetOutVol(MWPLY mwply) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00227F68 /* "E1122606 mwSfdGetOutVol: handle is invalid." */);
        return 0;
    }

    return MWSFRNA_GetOutVol(mwply);
}
