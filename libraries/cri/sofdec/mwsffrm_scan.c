// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsffrm_scan.c */
/* CRI Sofdec player: the frame sync switch, and a frame's user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char E1122629_mwPlySetFrmSync_inv_hn[];

/* With 1, pictures that are late are still handed to the game in place of being dropped. An invalid player is
   reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlySetFrmSync
void mwPlySetFrmSync(MwsfdPly *ply, int frmSync) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122629_mwPlySetFrmSync_inv_hn);
        return;
    }
    ply->frmSync = frmSync;
}

/* Puts a picture's extra data, without its 4-byte opening mark, into the picture record handed to the game. Nothing
   is given while extra-data reading is off or the game has supplied no area for it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwply_GetFrmUsrData (the same bytes as this function, under the donor's name)
void mwsffrm_SetPicUsrInf(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out) {
    MwsfdPicUsrBuf *sys = &ply->sysPicUsrBuf;
    MwsfdPicUsrBuf *cur = ply->picUsrBuf;
    char *data = frm->picUsr->data;
    int size = frm->picUsr->len;

    if (MWSFD_GetUsePicUsr() != 1 || cur == sys) {
        out->usrdat = 0;
        out->usrdatlen = 0;
        return;
    }
    if (data != 0 && size >= 5) {
        data += 4;
        size -= 4;
    }
    out->usrdat = data;
    out->usrdatlen = size;
}

/* Works out a picture's number from its time: the time (in `tunit` parts of a second) times the picture rate (`fps`,
   in thousandths of pictures a second). The sum is done in 64 bits so it cannot overflow.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwply_MulDivMs, which does the same through UTY_MulDiv (the same bytes as this function, under the donor's name)
int mwsffrm_CalcFrmCnt(int time, int fps, int tunit) {
    long t = time;
    long f = fps;
    long u = tunit;

    return t * f / (u * 1000);
}
