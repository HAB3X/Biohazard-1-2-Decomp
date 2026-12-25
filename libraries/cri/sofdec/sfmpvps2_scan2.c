// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpvps2_scan2.c */
/* CRI Sofdec video on the PlayStation 2 (SFMPVP): the callbacks of Sony's decoder, its kept state and the count of
   pictures.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpvps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "sdk/libmpeg.h"
#include "cri/mps_ob.h" /* Outbreak's layout */

extern sceMpeg sfmpvp_bkup_buf;
extern int sfmpvp_mpeg_errflg;
extern char sfmpvp_mpeg_errdata[8];
int viBufStopDMA(SfdIpuStream *stream);
int viBufRestartDMA(SfdIpuStream *stream);

/* Runs when Sony's movie decoder reports an error: keeps the error's 8 bytes of details for the library and for the
   decoder, and reports it on the movie decoder (CRI's error 0xFF000F40). Out: 1.
   Sony's decoder calls it (registered by SFMPVP_Create) when it meets a fault while a picture is decoded.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c mpegError
int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player) {
    SfdMpv *mpv;
    sfmpvp_mpeg_errflg = 1;
    __builtin_memcpy(sfmpvp_mpeg_errdata, cbdata, 8);
    mpv = player->trn[2].hn.mpv;
    __builtin_memcpy(&mpv->ipu.error, cbdata, 8);
    SFLIB_SetErr(player, 0xFF000F40);
    return 1;
}

/* Runs when Sony's movie decoder asks for its feed to stop. Out: 1.
   Sony's decoder calls it (registered by SFMPVP_Create) while a picture is decoded.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c mpegStopDMA
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufStopDMA(&mpv->ipu.stream);
    return 1;
}

/* Runs when Sony's movie decoder asks for its feed to carry on. Out: 1.
   Sony's decoder calls it (registered by SFMPVP_Create) while a picture is decoded.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c mpegRestartDMA
int mpegRestartDMA(int unused0, int unused1, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufRestartDMA(&mpv->ipu.stream);
    return 1;
}

/* Saves the state of Sony's decoder (72 bytes) while a movie decoder is rebuilt.
   Runs when a stopped movie's decoder is rebuilt (SFMPVP_Destroy, from sfply_ResetHn).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c sfmpvp_SaveMpvp
void sfmpvp_SaveMpvp(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&sfmpvp_bkup_buf, &mpv->ipu.mpeg, 0x48);
}

/* Puts the saved state of Sony's decoder back.
   Runs when a stopped movie's decoder is rebuilt (SFMPVP_Create, from sfply_ResetHn).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c sfmpvp_RestoreMpvp
void sfmpvp_RestoreMpvp(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&mpv->ipu.mpeg, &sfmpvp_bkup_buf, 0x48);
}

/* Counts the pictures that start in a newly arrived stretch of picture data, by their start marks (the 4 bytes 0, 0, 1,
   0; kind 4 in MPV_SearchDelim's terms). A mark that is cut in two between the last stretch and this one is caught too,
   by keeping the last three bytes each time. The counts move through a short pipeline (found, then next, then counted)
   so a picture is only counted as usable once the data after it has arrived.
   Runs while a movie plays, for each picture packet (sfmps_CopyVideo).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_SearchPsc
void SFMPVP_SearchPsc(void *sfd, unsigned char *data, int size) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;
    unsigned char win[6];
    unsigned char *hit;
    int i = 0;
    int skip;
    ipu->pscCount += ipu->pscNext;
    ipu->pscNext = ipu->pscFound;
    ipu->pscFound = 0;
    win[0] = ipu->tail0;
    win[1] = ipu->tail1;
    win[2] = ipu->tail2;
    win[3] = data[0];
    win[4] = data[1];
    win[5] = data[2];
    while (i < (size < 4 ? size : 3)) {
        if (win[i] == 0 && win[i + 1] == 0 && win[i + 2] == 1 && win[i + 3] == 0) {
            ipu->pscFound++;
            break;
        }
        i++;
    }
    if (size < 3) {
        ipu->tail0 = win[size];
        ipu->tail1 = win[size + 1];
        ipu->tail2 = win[size + 2];
    } else {
        ipu->tail0 = data[size - 3];
        ipu->tail1 = data[size - 2];
        ipu->tail2 = data[size - 1];
    }
    while (size >= 4) {
        hit = MPV_SearchDelim(data, size, 4);
        if (hit == 0) {
            break;
        }
        ipu->pscFound++;
        hit += 4;
        skip = hit - data;
        data = hit;
        size -= skip;
    }
}
