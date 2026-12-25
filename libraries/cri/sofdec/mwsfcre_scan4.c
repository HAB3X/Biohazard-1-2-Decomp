// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan4.c */
/* CRI Sofdec player, creation: taking the frame buffers, and reading a movie's header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct MwsfdFrmBufs {
    void *frm;  /* the reference frames: width * height * 9 / 2 + 10304 bytes */
    void *dec;  /* the decoder's fixed work */
} MwsfdFrmBufs;

extern char E204161_mwPlyGetHdrInf_NULL_pointer[];
extern char E204162_mwPlyGetHdrInf_bufsize_error[];
int mwsfcre_ConvBufFmtFromMwsfd(int format);
void *MWSFD_Malloc(MwsfdPly *ply, int size);
int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf);
int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);

/* Takes the memory for the picture decoder's reference pictures (the decoded pictures it keeps, because later ones
   are stored as changes from them) and its fixed working room. Out: 0, or -1 when memory runs out. mwsfcre_CreateSfd
   calls it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocRfb
int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs) {
    int ret = 0;
    int size[2];
    int n;

    /* The decoder's fixed work: 0x840D0 = 540,880 bytes. The reference pictures: 4.5 bytes a point ("* 9 / 2": three
       pictures at 1.5 bytes a point), plus 10,304 bytes. */
    size[1] = 0x840D0;
    n = cprm->maxWidth * cprm->maxHeight;
    size[0] = n * 9 / 2 + 10304;
    bufs->frm = MWSFD_Malloc(ply, size[0]);
    bufs->dec = MWSFD_Malloc(ply, size[1]);
    if (bufs->frm == 0 || bufs->dec == 0) {
        ret = -1;
    }
    return ret;
}

/* Takes the memory for each of the pictures that can wait to be shown: 1,024 bytes a 16-by-16 block in 4-byte colour
   (layout 2), else 384, plus 64 bytes each. Out: 0, or -1 when memory runs out. mwsfcre_CreateSfd calls it when the
   game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocTab
int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm) {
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
    for (i = 0; i < nfrm; i++) {
        frm[i] = MWSFD_Malloc(ply, size);
        if (frm[i] == 0) {
            ret = -1;
        }
    }
    return ret;
}

void MWSFFRM_AnalyTotalFrmNum(char *buf, int size, MwsfdHdrInf *hdr);

/* Looks at the start of a movie file and reports what it is: kind, picture size, pictures a second, sound rate and
   channels, and number of pictures. In: `buf`, `size`, the file's first bytes (`size` in bytes); `out`, where to put
   the details. The "valid" mark is 0 when no movie is found or this player cannot play it. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwPlyGetHdrInf
void mwPlyGetHdrInf(char *buf, int size, MwsfdHdrInf *out) {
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
    MWSFFRM_AnalyTotalFrmNum(buf, size, &hdr);
    hdr.valid = mwsfdcre_IsPlayableByHdrInf(&hdr);
    *out = hdr;
}

/* Says whether this player can play a movie with the given details. It needs: a known kind (0 is unknown); a picture
   of no more than 414,720 points in all (720 times 576; only the total is checked, so 1,000 by 400 also passes); not
   a bare picture stream (kind 2); and, for a movie with sound (kind 1), a sound rate of 0 (no sound), 6,000, 12,000,
   24,000 or 48,000 values a second. Out: 1 when it can play it, 0 when it cannot. mwPlyGetHdrInf asks it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
