// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsffrm_scan2.c */
/* CRI Sofdec player: the frame's field type, giving it back, counts, and the colour adjustment switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char E301271_mwsffrm_DecideFrmType_Invalid_Pstruct[];
extern char E1122615_mwPlyRelCurFrm_inv_hn[];
extern char E202231_mwPlyGetNumSkipDisp_inv_hn[];

/* Says whether a picture is one whole image (0) or two half-images taken a moment apart and woven together (2), from
   the decoder's layout details or from the picture's extra data. (A half-image, a "field", is every other line of a
   picture.) An unknown layout is reported. mwPlyGetCurFrm calls it each time it hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwsffrm_DecideFrmType
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm) {
    int ret = 0;

    /* The picture's structure: 1, the top half-image only; 2, the bottom one only; 3, a whole picture, woven unless
       it was taken all at once (progressive_frame); 0 is not a valid value. */
    switch ((unsigned int)frm->picture_structure) {
    case 1:
    case 2:
        ret = 2;
        break;
    case 3:
        if (frm->progressive_frame == 0) {
            ret = 2;
        }
        break;
    case 0:
    default:
        MWSFSVM_Error(E301271_mwsffrm_DecideFrmType_Invalid_Pstruct);
        break;
    }
    if (MWSFD_GetUsePicUsr() == 1 && MWSFD_IsFrmDivField(ply) == 1) {
        ret = 2;
    }
    return ret;
}

/* Keeps the layout details of the picture just handed to the game: whole or halves, colour layout, whether it was
   taken all at once, which half comes first, whether the first half is shown twice (repeat_first_field), and where
   the colour points sit. mwPlyGetCurFrm calls it each time it hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwply_SetPicInf, the same copy from DW4's own frame layout (the same bytes as this function, under the donor's name)
void mwsffrm_SaveFrmDetail(MwsfdPly *ply, SfdFrameInfo *frm) {
    MwsfdPicInf *pic = &ply->pic;

    pic->pictureStructure = frm->picture_structure;
    pic->chromaFormat = frm->chroma_format;
    pic->progressiveFrame = frm->progressive_frame;
    pic->topFieldFirst = frm->top_field_first;
    pic->repeatFirstField = frm->repeat_first_field;
    pic->chromaPosH = frm->rsv[0];
    pic->chromaPosV = frm->rsv[1];
    pic->rsv = 0;
}

/* Gives the extra data of the present picture: where it is and how long, in bytes. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c MWSFD_GetPicUsrDat
void MWSFD_GetPicUsrDat(MwsfdPly *ply, char **ud, int *udsize) {
    char *data = ply->ud;
    int size = ply->udsize;

    *udsize = size;
    *ud = data;
}

/* Says whether the present picture has extra data. Out: 1 when it has. mwPlyGetCurFrm's checks ask it each time a
   picture is handed to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c MWSFD_IsEnablePicUsr
int MWSFD_IsEnablePicUsr(MwsfdPly *ply) {
    return ply->ud != 0;
}

/* Gives the present picture back to the decoder once the game has drawn it, so its memory can be used again. Giving
   the same picture back twice does nothing. An invalid player is reported as an error. update_movie calls it every
   frame (30 a second) after it has drawn the movie's picture.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlyRelCurFrm
void mwPlyRelCurFrm(MwsfdPly *ply) {
    int limit;
    int count;
    void *frm;
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122615_mwPlyRelCurFrm_inv_hn);
        return;
    }
    limit = ply->limit;
    count = ply->count;
    frm = ply->curFrm;
    sfd = mwPlyGetSfdHn(ply);
    if (count < limit) {
        SFD_RelFrm(sfd, frm);
        ply->limit = ply->count = ply->count + 1;
    }
}

/* Gives the number of the last picture handed to the game, from the two counts the player keeps: one more than the
   count when the count is below the limit; the count itself when they are equal; 0 when the count is above the limit.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c MWSFD_GetLastFrmCnt
int MWSFD_GetLastFrmCnt(MwsfdPly *ply) {
    int limit = ply->limit;
    int count = ply->count;
    int next;

    if (count < limit) {
        next = count + 1;
    } else if (limit == count) {
        next = count;
    } else {
        next = 0;
    }
    return next;
}

/* Gives how many decoded pictures were never shown because they were late. 0 with an error report for an invalid
   player. mwPlyGetNumDropFrm and mwPlyGetPlyInf call it; the game asks mwPlyGetPlyInf every frame while a movie
   plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsffrm_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetNumSkipDisp
int mwPlyGetNumSkipDisp(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E202231_mwPlyGetNumSkipDisp_inv_hn);
        return 0;
    }
    return ply->numSkipDisp;
}

/* Switches a player's colour correction off and marks the movie's header as not yet checked for it. mw_sfd_start_ex
   calls it each time a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MWSFFRM_ClearColAdj(MwsfdPly *ply) {
    MwsfdColAdj *ca = &ply->colAdj;

    ca->checked = 0;
    ca->on = 0;
    MWSFSFX_SetColAdj(ply, 0);
}

/* Says whether the movie's header has been checked and asks for colour correction. Out: 1 when both. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int MWSFD_IsUseColAdj(MwsfdPly *ply) {
    MwsfdColAdj *ca = &ply->colAdj;
    int checked = ca->checked;
    int on = ca->on;
    int use = 0;

    if (checked == 1) {
        use = on == checked;
    }
    return use;
}
