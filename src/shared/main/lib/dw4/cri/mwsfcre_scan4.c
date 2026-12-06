// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sfmpv.h"

typedef struct MwsfdFrmBufs {
    void *frm;  /* the frame pool: width * height * 9 / 2 + 10304 bytes */
    void *dec;  /* the decoder's fixed work */
} MwsfdFrmBufs;

extern char E204161_mwPlyGetHdrInf_NULL_pointer[];

extern char E204162_mwPlyGetHdrInf_bufsize_error[];

int mwsfcre_ConvBufFmtFromMwsfd(int format);

void *MWSFD_Malloc(MwsfdPly *ply, int size);

int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf);

int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);

int mwsfcre_ConvBufFmtFromMwsfd(int format);

/* matching construct: two orders tried: the buffer pointers read into locals first */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocRfb
int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs)  {
    int ret = 0;
    int size[2];
    int n;
    void *frm;
    void *dec;

    size[1] = 0x840D0;
    n = cprm->maxWidth * cprm->maxHeight;
    size[0] = n * 9 / 2 + 10304;
    bufs->frm = MWSFD_Malloc(ply, size[0]); /* Outbreak's has no preset frame buffers */
    bufs->dec = MWSFD_Malloc(ply, size[1]);
    if (bufs->frm == 0 || bufs->dec == 0)
        ret = -1;
    return ret;
}

/* The pool of frame buffers for the decoder, the number of frames and the size of each held by the
 * creation parameters; the caller's table is used when one was registered. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocTab
int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm)  {
    int ret = 0;
    int width = cprm->maxWidth;
    int height = cprm->maxHeight;
    int mbWidth;
    int mbHeight;
    int fmt;
    int nfrm;
    int size;
    int i;

    nfrm = cprm->nfrmPoolWk;
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    mbWidth = width / 16;
    mbHeight = height / 16;
    size = (fmt == 2 ? mbWidth * mbHeight * 1024 : mbWidth * mbHeight * 384) + 64;
    for (i = 0; i < nfrm; i++) { /* Outbreak's has no preset frame buffers */
        frm[i] = MWSFD_Malloc(ply, size);
        if (frm[i] == 0) {
            ret = -1;
        }
    }
    return ret;
}

void MWSFFRM_AnalyTotalFrmNum(char *buf, int size, MwsfdHdrInf *hdr);

// src: DW4 src/cri/mwsfcre.c mwPlyGetHdrInf
void mwPlyGetHdrInf(char *buf, int size, MwsfdHdrInf *out)  {
    MwsfdHdrInf hdr;
    SfdAnaInf inf;

    if (buf == 0 || out == 0) {
        MWSFSVM_Error(E204161_mwPlyGetHdrInf_NULL_pointer);
        return;
    }
    if (size <= 0) {
        MWSFSVM_Error(E204162_mwPlyGetHdrInf_bufsize_error);
        return;
    }
    memset(&hdr, 0, sizeof(hdr));
    SFD_AnalyCreInf(buf, size, &inf);
    if (inf.found == 0 || inf.isAv == 0) {
        *out = hdr;
        out->valid = 0;
        return;
    }
    hdr.type = mwsfcre_DecideFtypeByHdrInf(&inf);
    hdr.width = inf.width;
    hdr.height = inf.height;
    hdr.rate = inf.frameRate;
    hdr.audioFreq = inf.sfreq;
    hdr.audioNch = inf.nch;
    MWSFFRM_AnalyTotalFrmNum(buf, size, &hdr); /* Outbreak's counts the frames only */
    hdr.valid = mwsfdcre_IsPlayableByHdrInf(&hdr);
    *out = hdr;
}

/* Whether the player can play a stream with this header: a known type, a picture no larger than 720x576 and,
   for type 1, an audio rate it supports. */
// src: DW4 src/cri/mwsfcre.c mwsfdcre_IsPlayableByHdrInf
int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr) {
    if (hdr->type == 0) {
        return 0;
    }
    if (hdr->width * hdr->height > 720 * 576) {
        return 0;
    }
    if (hdr->type == 2) {
        return 0;
    }
    if (hdr->type == 1) {
        switch (hdr->audioFreq) {
        case 0:
        case 6000:
        case 12000:
        case 24000:
        case 48000:
            break;
        default:
            return 0;
        }
    }
    return 1;
}

int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf);

int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);

void *MWSFD_Malloc(MwsfdPly *ply, int size);
