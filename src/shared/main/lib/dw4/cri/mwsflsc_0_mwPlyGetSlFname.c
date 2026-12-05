// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"

int mwPlyGetNumSlFiles(MwsfdPly *ply);

int MWSFLSC_GetStmId(MwsfdPly *ply, int no);

char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);

extern char D_00221FE0[];

extern char D_00222010[];

// src: DW4 src/cri/mwsflsc.c mwPlyGetSlFname
char *mwPlyGetSlFname(MwsfdPly *ply, int no)  {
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

int MWSFLSC_GetStmId(MwsfdPly *ply, int no);

char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);
