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

/* Makes the pipe (a queue of bytes) a movie's extra data is collected in, when the player uses it. (CRI calls this
   extra data "tag" information: data a movie can carry besides pictures and sound, such as a depth movie's range.)
   Out: the pipe, or 0 when not used. If it cannot be made, the error is reported and the whole player is freed.
   mwPlyCreateSofdec calls it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Frees the pipe for the movie's extra data. mwSfdDestroy calls it when the game removes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_DestroyAinfSj
void MWSFTAG_DestroyAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->destroy(sj);
    }
}

/* Connects the extra-data pipe to the decoder (as its pipe number 2, the decoder's place for a caller's pipe), so
   that part of the movie file flows into it. Out: 0 (also when there is nothing to connect), or -1 when the decoder
   refuses. mwPlyCreateSofdec calls it when the game makes a movie player, and mw_sfd_start_ex each time a movie
   starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Empties the pipe for the movie's extra data. mw_sfd_start_ex calls it each time a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ResetAinfSj
void MWSFTAG_ResetAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
}

/* Reads a movie's block of extra data and the picture converter's part of it, if not read yet. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Reads a movie's block of extra data and the picture converter's part of it again. mwsffrm_CheckAinf calls it when
   a picture is the first of a later file in an end-to-end run.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
   is used where it lies and the pipe is taken off the decoder. Nothing found is noted as "no block". MWSFTAG_SetTagInf
   and MWSFTAG_UpdateTagInf call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
        /* Take all the data out of the pipe (0x7FFFFFFF bytes, more than it can hold) and hand it back as free room. */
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

/* Gives a player an area of the game's to keep the extra-data block in. An area under 131,072 bytes (0x20000, 128 KB)
   draws a warning but is still used. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Hands the picture converter its part of the extra-data block (the stretch between "SFXINFS" and "SFXINFE"), or
   nothing when there is none. MWSFTAG_SetTagInf and MWSFTAG_UpdateTagInf call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Takes the extra-data pipe off the decoder (its pipe number 2). Out: 0, or -1 when the decoder refuses.
   mwsftag_GetAinfFromSj calls it once the block has been found.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Gives the extra data the picture converter is using: where it is and its length in bytes. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfFx
void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size) {
    SfdSjChunk zinf;

    SFX_GetTagInf(ply->sfx, &zinf.data, &zinf.len);
    *data = zinf.data;
    *size = zinf.len;
}

/* Forgets a player's extra-data block, and sets its count of files seen to -1, so the first file of a movie counts as
   new. mwPlyCreateSofdec calls it when the game makes a movie player, and mw_sfd_start_ex each time a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MWSFTAG_InitTagInf(MwsfdPly *ply) {
    MwsfdAddInf *inf = &ply->addInf;

    inf->valid = 0;
    inf->addr = 0;
    inf->size = 0;
    ply->usrBuf.concatCnt = -1;
}
