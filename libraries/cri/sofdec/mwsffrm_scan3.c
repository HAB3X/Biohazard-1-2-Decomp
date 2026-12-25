// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsffrm_scan3.c */
/* CRI Sofdec player: handing out the frame to show, with its user data and colour adjustment.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfh.h"
#include "cri/string_2.h"

/* Gives a player's "hand out late pictures too" switch (1 on, 0 off). mwPlyGetFrmSync calls it; no code in either
   game calls that.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c MWSFD_GetFrmSync
int MWSFD_GetFrmSync(MwsfdPly *ply) {
    return ply->frmSync;
}

void MWSFTAG_UpdateTagInf(MwsfdPly *ply);

/* Reads the movie's extra data again (CRI's "tag" information: data a movie can carry besides pictures and sound)
   when a picture is the first of a later file in an end-to-end run of files. mwPlyGetCurFrm calls it each time it
   hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwsffrm_CheckAinf(MwsfdPly *ply, MwsfdFrm *frm) {
    if (ply->usrBuf.concatCnt < frm->concat_cnt) {
        MWSFTAG_UpdateTagInf(ply);
    }
    ply->usrBuf.concatCnt = frm->concat_cnt;
}

int MWSFD_IsEnablePicUsr(MwsfdPly *ply);

/* For a picture with extra data: switches colour correction on or off by what that data says (on when it carries
   CRI's "C" mark). mwPlyGetCurFrm calls it each time it hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwsffrm_CheckColAdjByFrm(MwsfdPly *ply) {
    int use = MWSFD_IsEnablePicUsr(ply);

    if (use == 1) {
        if (MWSFSFX_IsFrmCcs(ply) == use) {
            MWSFD_SetColAdj(ply, 1);
        } else {
            MWSFD_SetColAdj(ply, 0);
        }
    }
}

int SFD_GetSofdecHeader(void *sfd, void **hdr, unsigned int *size);
void mwsffrm_SfhColAdj(MwsfdPly *ply, SfhHn *sfh);

/* Checks once per movie, from the movie's header, whether the movie wants colour correction (colour type 3 does).
   The header must be in the data read so far and at least 2,048 bytes long. mwPlyGetCurFrm calls it each time it
   hands a picture to the game; after the first time it returns at once.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwsffrm_CheckColAdj(MwsfdPly *ply) {
    void *hdr;
    unsigned int size;
    SfhHn *sfh;
    MwsfdColAdj *ca = &ply->colAdj;

    if (ca->checked == 1) {
        return;
    }
    ca->checked = 1;
    ca->on = 0;
    if (SFD_GetSofdecHeader(ply->sfd, &hdr, &size) != 0) {
        return;
    }
    if (size < 0x800) {
        return;
    }
    if (hdr == 0) {
        return;
    }
    sfh = SFH_Create(hdr, size);
    if (sfh != 0) {
        mwsffrm_SfhColAdj(ply, sfh);
        SFH_Destroy(sfh);
    }
}

/* Reads the colour type of the first picture track from a movie header and switches the player's colour correction
   on (type 3) or off. 0xE0 is the number a movie file gives its first picture track. mwsffrm_CheckColAdj calls it
   once per movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwsffrm_SfhColAdj(MwsfdPly *ply, SfhHn *sfh) {
    int ok;
    int exist;
    int type;
    MwsfdColAdj *ca = &ply->colAdj;

    if (SFH_IsSfdHeader(sfh, &ok) == 0 || ok == 0) {
        return;
    }
    /* Is there a first picture track (track 0xE0)? Then read its colour type. */
    if (SFH_IsExistStmId(sfh, 0xE0, &exist) == 0 || exist == 0) {
        return;
    }
    if (SFH_AnlyFtrColType(sfh, 0xE0, &type) == 0) {
        return;
    }
    if (type == 3) {
        ca->on = 1;
        MWSFSFX_SetColAdj(ply, 1);
    } else {
        MWSFSFX_SetColAdj(ply, 0);
    }
}

extern char D_002208D0[]; /* "E1122614: mwPlyGetCurFrm: handle is invalid." */
void mwsffrm_SaveFrmDetail(MwsfdPly *ply, void *frm);
void mwl_convFrmInfFromSFD(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);
void mwsffrm_SavePicUsrDat(MwsfdPly *ply, SfdFrameInfo *frm);
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm);
int mwPlyIsNextFrmReady(MwsfdPly *ply);

/* Hands the game the picture to show now. update_movie calls it every frame (30 a second) while a movie plays, draws
   the picture, and gives it back with mwPlyRelCurFrm. In: `ply`, the player; `out`, the picture record to fill (its
   memory address is 0 when there is no picture yet). An invalid player is reported ("mwPlyGetCurFrm: handle is
   invalid").
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetCurFrm
void mwPlyGetCurFrm(MwsfdPly *ply, MwsfdFrm *out) {
    void *sfd;
    void *frm;
    int i;
    int skip;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002208D0);
        out->bufadr = 0;
        return;
    }
    /* Step 1. Ask the decoder for the picture whose time has come. */
    sfd = mwPlyGetSfdHn(ply);
    SFD_GetFrm(sfd, &frm);
    if (frm != 0) {
        /* Step 2. Unless late pictures are wanted: while a newer picture is already decoded too, drop this one,
           count it as not shown, and take the newer one. */
        if (ply->frmSync == 0) {
            /* match: as a for or while loop, the two ways out at the top are laid out differently. */
            i = 0;
            skip = ply->cre.nfrmPoolWk;
            do {
                if (i >= skip) {
                    break;
                }
                i++;
                if (mwPlyIsNextFrmReady(ply) != 1) {
                    break;
                }
                SFD_RelFrm(sfd, frm);
                ply->numSkipDisp++;
                SFD_GetFrm(sfd, &frm);
            } while (1);
        }
        /* Step 3. Fill in the record: check for colour correction, keep the layout details, convert the decoder's
           details, copy the extra data, and say whether it is one image or two halves. */
        if (frm != 0) {
            mwsffrm_CheckColAdj(ply);
            ply->limit++;
            ply->curFrm = frm;
            mwsffrm_SaveFrmDetail(ply, frm);
            mwl_convFrmInfFromSFD(ply, frm, out);
            mwsffrm_SavePicUsrDat(ply, frm);
            mwsffrm_CheckAinf(ply, out);
            mwsffrm_CheckColAdjByFrm(ply);
            out->frmType = mwsffrm_DecideFrmType(ply, (SfdFrameInfo *)frm);
            return;
        }
    }
    out->bufadr = 0;
}

void SUD_SearchSudDat(char *text, int length, char **found, int *value);

/* Copies the part of a picture's extra data that belongs to this library (found by its tag) into the player's own
   area, and passes it on to the picture converter. Data longer than the area is cut to the area's size. Nothing is
   kept when extra-data reading is off. mwPlyGetCurFrm calls it each time it hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwply_UpdatePicUsrData (the same bytes as this function, under the donor's name)
void mwsffrm_SavePicUsrDat(MwsfdPly *ply, SfdFrameInfo *frm) {
    SfdSjChunk *usr = frm->picUsr;
    char *addr = usr->data;
    int size = usr->len;
    char *data;
    int len;

    if (MWSFD_GetUsePicUsr() != 1) {
        return;
    }
    if (ply->udbuf == 0) {
        return;
    }
    if (addr != 0 && size >= 5) {
        SUD_SearchSudDat(addr + 4, size - 4, &data, &len);
    } else {
        data = 0;
        len = 0;
    }
    if (data != 0 && len > 0) {
        if (ply->udbufsize < len) {
            len = ply->udbufsize;
        }
        memset(ply->udbuf, 0, ply->udbufsize);
        memcpy(ply->udbuf, data, len);
        ply->ud = ply->udbuf;
        ply->udsize = len;
    } else {
        ply->ud = 0;
        ply->udsize = 0;
    }
    MWSFSFX_SetPicUsrDat(ply, ply->ud, ply->udsize);
}

int mwsffrm_AnalyTotalFrm(SfhHn *hdr);

/* Reads the number of pictures from the header near the start of a movie file. The header is looked for at the
   second and then the third 2,048-byte block. The count is -1 when it is not found. mwPlyGetHdrInf calls it; no code
   in either game calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c MWSFFRM_AnalyTotalFrmNum
void MWSFFRM_AnalyTotalFrmNum(char *buf, unsigned int size, MwsfdHdrInf *hdr) {
    SfhHn *sfh;
    int sect;
    int ok;
    int off;

    hdr->frmnum = -1;
    if (size < 2048 || buf == 0) {
        return;
    }
    for (sect = 2; sect < 4; sect++) {
        off = (sect << 11) - 2048;
        sfh = SFH_Create(buf + off, size - off);
        if (sfh == 0) {
            continue;
        }
        if (SFH_IsSfdHeader(sfh, &ok) == 0 || ok == 0) {
            SFH_Destroy(sfh);
            continue;
        }
        hdr->frmnum = mwsffrm_AnalyTotalFrm(sfh);
        SFH_Destroy(sfh);
        break;
    }
}

extern char D_00220900[]; /* "E201301: MWSFD: GetFps failed." */
int mwl_convBufFmtFromSFD(unsigned int ptype);
int mwl_convPtypeFromSFD(unsigned int ptype);
int mwsffrm_CalcFrmCnt(int time, int fps, int tunit);
void mwsffrm_SetPicUsrInf(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);

/* Turns the decoder's details of a picture into the record handed to the game: memory, layout, size, type, time,
   error counts, and the picture's number in the whole run and in its own file, worked out from its time and the
   picture rate. When the picture rate cannot be read, that is reported ("GetFps failed"). mwPlyGetCurFrm calls it
   each time it hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwply_SetFrmInf (the same bytes as this function, under the donor's name)
void mwl_convFrmInfFromSFD(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out) {
    void *sfd = ply->sfd;
    unsigned char *bufadr = frm->buf;
    int buffmt = mwl_convBufFmtFromSFD(frm->bufFmt);
    int width = frm->width;
    int height = frm->height;
    int x_mb = frm->x_mb;
    int y_mb = frm->y_mb;
    int ptype = mwl_convPtypeFromSFD(frm->picType);
    int tunit = frm->unit;
    int time = frm->cat_time;
    int time_per_file = frm->time_per_file;
    int concat_cnt = frm->concat_cnt;
    int errcnt = frm->errcnt;
    int rcvcnt = frm->rcvcnt;
    int fps;
    int fno;
    int fno_per_file;

    if (SFD_GetFps(sfd, &fps) != 0) {
        MWSFSVM_Error(D_00220900);
    }
    fno = mwsffrm_CalcFrmCnt(time, fps, tunit);
    fno_per_file = mwsffrm_CalcFrmCnt(time_per_file, fps, tunit);
    out->bufadr = bufadr;
    out->buffmt = buffmt;
    out->width = width;
    out->height = height;
    out->x_mb = x_mb;
    out->y_mb = y_mb;
    out->ptype = ptype;
    out->fps = fps;
    out->fno = fno;
    out->time = time;
    out->tunit = tunit;
    out->concat_cnt = concat_cnt;
    out->time_per_file = time_per_file;
    out->fno_per_file = fno_per_file;
    out->errcnt = errcnt;
    out->rcvcnt = rcvcnt;
    mwsffrm_SetPicUsrInf(ply, frm, out);
}
