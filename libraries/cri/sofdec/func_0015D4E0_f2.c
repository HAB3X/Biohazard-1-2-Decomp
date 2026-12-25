// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 2 ONLY | libraries > cri > sofdec > func_0015D4E0_f2.c */
/* CRI Sofdec player: its frame sync setting.
   From a matched decomp.me scratch (decomp.me/scratch/QxXsS).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;

extern char f2_D_002274A0[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
Sint32 MWSFD_GetFrmSync(MWPLY mwply);

/* Gives a movie player's "hand out late pictures too" switch: 1, a picture that is late is still handed to the game;
   0, it is dropped. 0 with an error report for an invalid player. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME QxXsS.c mwPlyGetAdxtHn (the same bytes as this function, under the donor's name)
Sint32 mwPlyGetFrmSync(MWPLY mwply) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(f2_D_002274A0 /* "E2010801: mwPlyGetFrmSync: handle is invalid." */);
        return 0;
    }

    return MWSFD_GetFrmSync(mwply);
}
