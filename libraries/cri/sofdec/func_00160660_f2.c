// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00160660_f2.c */
/* CRI Sofdec player: the playback speed.
   From a matched decomp.me scratch (decomp.me/scratch/8x5mt).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;

extern char D_002280C8[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
void *mwPlyGetSfdHn(MWPLY mwply);
void SFD_SetSpeed(void *sfd, Sint32 speed);

/* Sets how fast a movie plays, in thousandths: 1,000 is normal speed, 500 half speed. An invalid player is reported as
   an error. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME 8x5mt.c mwPlyFxSetOutZoffset (the same bytes as this function, under the donor's name)
void mwPlySetSpeed(MWPLY mwply, Sint32 speed) {
    void *sfd;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_002280C8 /* "E302251: mwPlySetSpeed: handle is invalid." */);
        return;
    }

    sfd = mwPlyGetSfdHn(mwply);
    SFD_SetSpeed(sfd, speed);
}
