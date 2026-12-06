// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFBUF_GetTermFlg func_00167A40
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00167A40 SFBUF_GetTermFlg
#endif
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

int sfmpv_GetTermDst(SfdPly *player);

int sfmpv_GetTermSrc(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_GetTermDst
int sfmpv_GetTermDst(SfdPly *player)  {
    return SFBUF_GetTermFlg(player, player->trn[2].bufOut[0]);
}

// src: DW4 src/cri/sfmpv.c sfmpv_GetTermSrc
int sfmpv_GetTermSrc(SfdPly *player)  {
    return SFBUF_GetTermFlg(player, player->trn[2].bufIn);
}

/* Reports the decoder's status: 0 is fine, -2 and -3 only when nothing was read, anything else as `code`. */
int sfmpv_ChkMpvErr(SfdPly *player, unsigned int status, int n, int code) {
    switch (status) {
    case 0:
        return 0;
    case 0xFFFFFFFE:
        if (n > 0) {
            return 0;
        }
        return sfd_ReportError(player, status);
    case 0xFFFFFFFD:
        if (n > 0) {
            return 0;
        }
        return sfd_ReportError(player, status);
    default:
        return sfd_ReportError(player, code);
    }
}

int sfmpv_ComplementPts(SfdTim *timer, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop);

/* The picture's time from the time stamp queued at its picture header, or -1. */
void sfmpv_ReadPtsQue(SfdPly *player, M2vPicAtr *pic, SfdSjChunk *chunk, int *time, int newGop) {
    SfdTrnSlot *slot = &player->trn[2];
    SfdMpv *mpv;
    int index;
    char *pos;
    SfdItem entry;

    mpv = slot->hn.mpv;
    index = slot->bufIn;
    *time = -1;
    pos = MPV_SearchDelim(chunk->data, chunk->len, 4);
    if (pos == 0) {
        return;
    }
    SFPTS_ReadPtsQue(player, index, (unsigned int)pos, &entry);
    if (entry.pos < 0) {
        return;
    }
    *time = sfmpv_ComplementPts(&player->tim, &mpv->ptscomp, pic, &entry, newGop);
}

// src: DW4 src/cri/sfmpv.c sfmpv_InitComplementPts
void sfmpv_InitComplementPts(SfdPtsComp *comp)  {
    SfdItem *ent = &comp->ptsent;
    comp->tmpref = 0;
    comp->ofst = 0;
    comp->max = 0;
    ent->pos = -1;
    ent->addr = 0;
    ent->size = -1;
}

extern int SFTIM_prate[];
int sfmpv_Nfrm2Pts(int n, int rate);

/* The picture's time stamp: the queued PTS counted from the stream's first, or, for pictures sharing a PTS
   entry, that plus the frames since the picture that carried it. */
// src: DW4 src/cri/sfmpv.c sfmpv_ComplementPts
int sfmpv_ComplementPts(SfdTim *timer, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop) {
    int rate = SFTIM_prate[pic->frame_rate_code];
    int number = pic->temporal_reference;
    int origin;
    int time;
    int distance;

    if (timer->baseTime < 0) {
        origin = entry->pos - sfmpv_Nfrm2Pts(number, rate);
        if (origin < 0) {
            origin = 0;
        }
        timer->baseTime = origin;
    }
    time = entry->pos - timer->baseTime;
    if (time < 0) {
        time = 0;
    }
    if (memcmp(&comp->ptsent, entry, 4) != 0) {
        int type = pic->picture_coding_type;

        comp->ptsent = *entry;
        comp->tmpref = number;
        comp->ofst = 0;
        if (type == 3) {
            comp->max = 1;
        } else {
            comp->max = 0;
        }
    } else {
        if (newGop) {
            comp->ofst += comp->max + 1;
            comp->max = 0;
            comp->tmpref = 0;
        }
        distance = number - comp->tmpref;
        comp->max = (comp->max > distance) ? comp->max : distance;
        time += sfmpv_Nfrm2Pts(comp->ofst + distance, rate);
        if (time < 0) {
            time = 0;
        }
    }
    return time;
}
