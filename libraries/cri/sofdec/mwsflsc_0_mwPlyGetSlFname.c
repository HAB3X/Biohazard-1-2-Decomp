// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyGetSlFname.c */
/* CRI Sofdec player: a file name by its place in the list.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

int mwPlyGetNumSlFiles(MwsfdPly *ply);
int MWSFLSC_GetStmId(MwsfdPly *ply, int no);
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);
extern char D_00221FE0[];
extern char D_00222010[];

/* Gives the name of the file at a given place in a player's queue; 0 when there is none. An invalid player or a
   negative place is reported. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyGetSlFname
char *mwPlyGetSlFname(MwsfdPly *ply, int no) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221FE0 /* "E1122637: mwPlyGetSlFname: handle is invalid." */);
        return 0;
    }
    if (no < mwPlyGetNumSlFiles(ply)) {
        if (no < 0) {
            MWSFSVM_Error(D_00222010 /* "E10821B : Invalid value of stm_no : %d" */, no);
            return 0;
        }
        return MWSFLSC_GetStmFname(ply, MWSFLSC_GetStmId(ply, no));
    }
    return 0;
}
