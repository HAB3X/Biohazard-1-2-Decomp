// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx_scan.c */
/* CRI Sofdec effects: the movie's additional information, its tag block and the effects tag in it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

const char D_00221B00[] = "E201211 mwPlyCreate: can't create AddInfSJ";
const char D_00221B30[] = "CRITAGS";
const char D_00221B38[] = "CRITAGE";
const char D_00221B40[] = "W2121001 : mwPlyAttachAddInfBuf(): bufsize is short.";
const char D_00221B78[] = "SFXINFS";
const char D_00221B80[] = "SFXINFE";

void mwsftag_GetAinfFromSj(MwsfdPly *ply);
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply);
int MWSFTAG_ClearUsrSj(MwsfdPly *ply);
int mwsftag_IsPlayM1V(MwsfdPly *ply);

/* Makes the pipe a movie's extra tagged information is collected in, when the player uses it. Out: the pipe, or 0
   when not used. If it cannot be made, the error is reported and the whole player is freed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_CreateAinfSj
SfdSj *MWSFTAG_CreateAinfSj(MwsfdPly *ply) {
    SfdSj *sj;

    if (MWSFTAG_IsUseAinfSj(&ply->cre) == 0) {
        return 0;
    }
    sj = SJRBF_Create(ply->addInfBase, ply->addInfSize, 0);
    if (sj == 0) {
        MWSFSVM_Error(D_00221B00 /* "E201211 mwPlyCreate: can't create AddInfSJ" */);
        mwSfdDestroy(ply);
        return 0;
    }
    return sj;
}

/* Frees the pipe for extra tagged information.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_DestroyAinfSj
void MWSFTAG_DestroyAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->destroy(sj);
    }
}

/* Connects the tagged-information pipe to the decoder, so that part of the movie file flows into it. Out: 0 (also
   when there is nothing to connect), or -1 when the decoder refuses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetAinfSj
int MWSFTAG_SetAinfSj(MwsfdPly *ply) {
    SfdSj *sj;

    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    sj = ply->addInfSj;
    if (sj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, (int)sj, 0) != 0) {
        return -1;
    }
    return 0;
}

/* Empties the pipe for extra tagged information.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ResetAinfSj
void MWSFTAG_ResetAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
}

/* Reads a movie's block of tagged information and the picture converter's part of it, if not read yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetTagInf
void MWSFTAG_SetTagInf(MwsfdPly *ply) {
    MwsfdAddInf *inf = &ply->addInf;

    if (ply->addInfSj != 0 && inf->valid != 1) {
        mwsftag_GetAinfFromSj(ply);
        mwsftag_GetSFXinfFromAinf(ply);
    }
}

/* Reads a movie's block of tagged information and the picture converter's part of it again.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_UpdateAddInf (the same bytes as this function, under the donor's name)
void MWSFTAG_UpdateTagInf(MwsfdPly *ply) {
    if (ply->addInfSj == 0) {
        return;
    }
    mwsftag_GetAinfFromSj(ply);
    mwsftag_GetSFXinfFromAinf(ply);
}

/* Finds a movie's block of tagged information in what has been collected: the stretch between the words "CRITAGS"
   and "CRITAGE". With an area of the game's attached, the block is copied there and the pipe emptied; otherwise it
   is used where it lies and the pipe is taken off the decoder. Nothing found is noted as "no block".
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfd_GetCriTags (the same bytes as this function, under the donor's name)
void mwsftag_GetAinfFromSj(MwsfdPly *ply) {
    SfdSjChunk in;
    SfdSjChunk out;
    SfdSjChunk chunk;
    MwsfdAddInf *inf = &ply->addInf;
    SfdSj *sj = ply->addInfSj;
    MwsfdUsrBuf *ub;
    int size;

    size = sj->vtbl->getNumData(sj, 1);
    if (size == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    in.data = ply->addInfBase;
    in.len = size;
    if (SJ_SearchTag(&in, D_00221B30 /* "CRITAGS" */, D_00221B38 /* "CRITAGE" */, &out) == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    ub = &ply->usrBuf;
    if (ub->buf != 0) {
        memcpy(ub->buf, out.data, out.len);
        inf->addr = ub->buf;
        inf->size = out.len;
        inf->valid = 1;
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &chunk);
        sj->vtbl->putChunk(sj, 0, &chunk);
        sj->vtbl->reset(sj);
        return;
    }
    inf->addr = out.data;
    inf->size = out.len;
    inf->valid = 1;
    MWSFTAG_ClearUsrSj(ply);
}

/* Gives a player an area of the game's to keep the tagged-information block in. An area under 131,072 bytes draws a
   warning but is still used.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyAttachAddInfBuf
void mwPlyAttachAddInfBuf(MwsfdPly *ply, char *buf, int size) {
    MwsfdUsrBuf *ub = &ply->usrBuf;

    if (size < 0x20000) {
        MWSFSVM_Error(D_00221B40 /* "W2121001 : mwPlyAttachAddInfBuf(): bufsize is short." */);
    }
    ub->buf = buf;
    ub->size = size;
}

/* Hands the picture converter its part of the tagged-information block (the stretch between "SFXINFS" and
   "SFXINFE"), or nothing when there is none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsftag_GetSFXinfFromAinf
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply) {
    SfdSjChunk in;
    SfdSjChunk out;
    MwsfdAddInf *inf = &ply->addInf;
    void *sfx = ply->sfx;

    if (inf->addr == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    in.data = inf->addr;
    in.len = inf->size;
    if (SJ_SearchTag(&in, D_00221B78 /* "SFXINFS" */, D_00221B80 /* "SFXINFE" */, &out) == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    SFX_SetTagInf(sfx, out.data, out.len);
}

/* Takes the tagged-information pipe off the decoder. Out: 0, or -1 when the decoder refuses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ClearUsrSj
int MWSFTAG_ClearUsrSj(MwsfdPly *ply) {
    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    if (ply->addInfSj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, 0, 0) != 0) {
        return -1;
    }
    return 0;
}

/* Gives the tagged information the picture converter is using: where it is and how long.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfFx
void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size) {
    SfdSjChunk zinf;

    SFX_GetTagInf(ply->sfx, &zinf.data, &zinf.len);
    *data = zinf.data;
    *size = zinf.len;
}

/* Forgets a player's tagged-information block.
   Games: Both games.
   Versions: Japanese. */
void MWSFTAG_InitTagInf(MwsfdPly *ply) {
    MwsfdAddInf *inf = &ply->addInf;

    inf->valid = 0;
    inf->addr = 0;
    inf->size = 0;
    ply->usrBuf.concatCnt = -1;
}
