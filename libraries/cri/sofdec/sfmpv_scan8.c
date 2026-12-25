// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan8.c */
/* CRI Sofdec video: its ended flags, the decoder's status and the time stamps.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/uty.h"
#include "cri/string_2.h"

int sfmpv_ComplementPts(SfdTim *timer, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop);
int sfmpv_Nfrm2Pts(int n, int rate);
void sfmpv_PeekPicUsr(SfdSj *source, int *kind, char **data, int *size);
void sfmpv_CopyPicUsrInf(SfdSjChunk *dst, SfdSjChunk *src);
void SFLIB_LockCs(void *guard);
void SFLIB_UnlockCs(void *guard);

/* Says whether the picture stage's output is marked as finished (1) or not (0).
   Runs over and over while a movie plays (sfmpv_ExecServerSub).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_GetTermDst
int sfmpv_GetTermDst(SfdPly *player) {
    return SFBUF_GetTermFlg(player, player->trn[2].bufOut[0]);
}

/* Says whether the picture stage's input is marked as having had its last data (1) or not (0).
   Runs while a movie gets ready and plays (sfmpv_IsTerm, sfmpv_IsVbvEnough, sfmpv_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_GetTermSrc
int sfmpv_GetTermSrc(SfdPly *player) {
    return SFBUF_GetTermFlg(player, player->trn[2].bufIn);
}

/* Turns the picture decoder's answer into the stage's: 0 is fine; the two "need more data" answers (0xFFFFFFFE and
   0xFFFFFFFD, that is -2 and -3) are fine as long as something was read, else reported as they are; anything else is
   reported as the error code given. Out: 0, or the error.
   Runs as each picture is decoded or skipped while a movie plays (sfmpv_DecodeFrm and others).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkMpvErr
int sfmpv_ChkMpvErr(SfdPly *player, unsigned int status, int n, int code) {
    switch (status) {
    case 0:
        return 0;
    case 0xFFFFFFFE:
        if (n > 0) {
            return 0;
        }
        return SFLIB_SetErr(player, status);
    case 0xFFFFFFFD:
        if (n > 0) {
            return 0;
        }
        return SFLIB_SetErr(player, status);
    default:
        return SFLIB_SetErr(player, code);
    }
}

/* Finds a picture's time from the time stamp that was listed for the place its header lies at (the first picture mark,
   kind 4, in the data); -1 when there is none.
   Runs as each picture's details are read while a movie plays (sfmpv_DecodePicAtr).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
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

/* Clears the record of the last time stamp, from which the times of pictures without one are worked out (-1: none).
   Runs when the game sets up a movie player (sfmpv_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_InitComplementPts
void sfmpv_InitComplementPts(SfdPtsComp *comp) {
    SfdItem *ent = &comp->ptsent;
    comp->tmpref = 0;
    comp->ofst = 0;
    comp->max = 0;
    ent->pos = -1;
    ent->addr = 0;
    ent->size = -1;
}

/* Works out a picture's time (22,500 units a second). A file does not give every picture a time stamp, so pictures that
   share one stamp are spaced out from it by their order numbers. Times are counted from the first stamp in the file. A
   new stamp is told from the last one by its first 4 bytes, its time. An in-between picture (type 3) that brings a new
   stamp starts the count of pictures after it at 1. Out: the time, never negative.
   No C code calls it; one function still in assembly in the game calls it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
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

/* Sorts out which extra data goes with a decoded picture. A stand-alone or forward-guessed picture (types 1 and 2)
   first has its own data kept aside, in place 1 of the extra-data places. Then, when the next picture in the input is
   an in-between picture (type 3), this picture takes the data stored with that one; otherwise it takes the data kept
   aside.
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeFrm).
   Name: worked out from what it does, by Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetFrmPicUsr
void sfmpv_SetFrmPicUsr(SfdPly *player, SfdSlot *slot, void *source) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int kind;
    char *data;
    int size;
    if ((unsigned int)(slot->info.picture_coding_type - 1) < 2) {
        sfmpv_CopyPicUsrInf(&mpv->pool.slot[1], slot->blob);
    }
    sfmpv_PeekPicUsr(source, &kind, &data, &size);
    if (kind == 3) {
        memcpy(slot->blob->data, data, size);
        slot->blob->len = size;
    } else {
        sfmpv_CopyPicUsrInf(slot->blob, &mpv->pool.slot[1]);
    }
}

/* Stamps a decoded picture with its showing time: its time in its own file, the time in the whole end-to-end run, and
   the time on the movie's clock. When Sony's picture decoder (the PS2's own picture chip) counts the pictures, the time
   is worked out from that count: pictures times 1,000 divided by the rate in thousandths of pictures a second gives
   seconds, in the clock's units. The latest decoded time is kept for the "data running short" check.
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeFrm).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetFrmTime
void sfmpv_SetFrmTime(SfdPly *player, SfdSlot *slot) {
    SfdTim *timer = &player->tim;
    SfdTimeRec *in = &timer->cur;
    int t;
    int rate;
    slot->tunit = in->unit;
    slot->ftime = in->time - player->tim.vofst.time + timer->tally.total;
    slot->time_per_file = in->time;
    slot->cat_time = in->time + timer->tally.total;
    if (SFMPVP_IsSceMpegUsed(player) != 0) {
        rate = SFTIM_prate[slot->info.frame_rate_code];
        t = UTY_MulDiv(in->unit, (SFMPVP_GetFrameCount(player) - timer->concat_frmcnt) * 1000, rate);
        slot->time_per_file = t;
        slot->ftime = slot->cat_time = t + timer->tally.total;
    }
    if (timer->dec_time < slot->ftime) {
        timer->dec_time = slot->ftime;
        timer->dec_unit = slot->tunit;
    }
}

/* Takes the first picture memory that is free (state 0) and not held by the game, and marks it as being decoded into
   (state 1). It holds the library's lock (see libraries/README.md) so the game's side cannot take the same memory
   meanwhile. Out: its record, or 0 when there is none.
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeOneUnit).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_AllocFrm
SfdSlot *SFMPVF_AllocFrm(SfdPly *player) {
    char guard[16];
    SfdMpv *mpv;
    SfdSlot *slot;
    int i;
    int n;
    SFLIB_LockCs(guard);
    mpv = player->trn[2].hn.mpv;
    n = mpv->slotCount;
    slot = mpv->slots;
    for (i = 0; i < n; i++, slot++) {
        if (slot->state == 0 && slot->refs == 0) {
            slot->state = 1;
            break;
        }
    }
    if (i == n) {
        slot = 0;
    }
    SFLIB_UnlockCs(guard);
    return slot;
}
