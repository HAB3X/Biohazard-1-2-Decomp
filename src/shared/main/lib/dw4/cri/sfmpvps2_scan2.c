// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpvps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/support/eekernel.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/mpv.h"

extern sceMpeg sfmpvp_bkup_buf;

extern int sfmpvp_mpeg_errflg;

extern char sfmpvp_mpeg_errdata[8];

int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player);

int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);

int mpegRestartDMA(int unused0, int unused1, SfdPly *player);

int viBufStopDMA(SfdIpuStream *stream);

int viBufRestartDMA(SfdIpuStream *stream);

void sfmpvp_SaveMpvp(SfdPly *player);

void sfmpvp_RestoreMpvp(SfdPly *player);

int viBufStopDMA(SfdIpuStream *stream);

// src: DW4 src/cri/sfmpvps2.c mpegError
int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player)  {
    SfdMpv *mpv;
    sfmpvp_mpeg_errflg = 1;
    __builtin_memcpy(sfmpvp_mpeg_errdata, cbdata, 8);
    mpv = player->trn[2].hn.mpv;
    __builtin_memcpy(&mpv->ipu.error, cbdata, 8);
    sfd_ReportError(player, 0xFF000F40);
    return 1;
}

// src: DW4 src/cri/sfmpvps2.c mpegStopDMA
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufStopDMA(&mpv->ipu.stream);
    return 1;
}

// src: DW4 src/cri/sfmpvps2.c mpegRestartDMA
int mpegRestartDMA(int unused0, int unused1, SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufRestartDMA(&mpv->ipu.stream);
    return 1;
}

// src: DW4 src/cri/sfmpvps2.c sfmpvp_SaveMpvp
void sfmpvp_SaveMpvp(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&sfmpvp_bkup_buf, &mpv->ipu.mpeg, 0x48);
}

// src: DW4 src/cri/sfmpvps2.c sfmpvp_RestoreMpvp
void sfmpvp_RestoreMpvp(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&mpv->ipu.mpeg, &sfmpvp_bkup_buf, 0x48);
}

int viBufRestartDMA(SfdIpuStream *stream);
