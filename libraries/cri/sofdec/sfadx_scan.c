// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfadx_scan.c */
/* CRI Sofdec audio element (ADX): the steps that bring the audio into ADXT, lined up with the video; time, pause and
   seek.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* likely: SFTIM_GetAudioStartSample, _GetVideoStartSample, _SetStartTime and sfadxt_InsertSilence (high; DW4's code) */
#define SFTIM_GetAudioStartSample Sofdec_convert_cached_clock118_by_sample_rate_over22500_candidate
#define SFTIM_GetVideoStartSample Sofdec_video_position_in_audio_rate
#define SFTIM_SetStartTime Sofdec_store_audio_synchronization_position_pair_candidate
#define sfadxt_InsertSilence Sofdec_audio_insert_zero_encoded_blocks_through_ADXT_child_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"
#include "cri/string_2.h"
#include "libc/math_2.h"
#include "cri/cri_adxt.h"

extern char sfadxt_silence[];

void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck);
void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck);
int sfadxt_IsPrepEnd(SfdPly *h);
int sfadxt_IsEndDecinfo(AdxtObj *adxt);
void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1);
void sfadxt_DoPause(SfdPly *h, int value);
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);
void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target);
SfdRecAudio *sfadxt_GetHd(SfdPly *h);
int sfadxt_InsertSilence(SfdPly *h, int nch, int size);
int sfadxt_AdjDiscard(char *records, int length, int *found);
int sfadxt_GetNchSfreq(SfdPly *h, int *nch, int *rate);
char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size);

/* Sets the playing speed of a movie's sound, given in thousandths (1,000 is normal), by turning it into a change of
   pitch in semitones and hundredths of a semitone.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_SetSpeed
void SFADXT_SetSpeed(SfdPly *h, int speed) {
    SfdTrnSlot *slot = &h->trn[3];
    float cents;
    int semitones;
    int rest;

    cents = ((float)log(speed) - 6.907755f) * 1731.23401f; /* 1200 / ln 2 times ln(speed / 1000) */
    semitones = cents * 0.01f;
    rest = (int)cents - semitones * 100;
    ADXT_SetTranspose(slot->hn.adxt->adxt, semitones, rest);
}

/* The ordinary step of feeding a movie's sound: copies sound data from the movie's input into the sound player's
   pipe, at most 102,400 bytes a time. `out` is how many bytes were taken.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_CopyData
void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    SfdSj *sj = ctx->sj;
    SfdSjChunk ck;
    int n;
    sfadxt_GetFreeChunk(sj, ctx->cfg.bsize, &ck);
    n = ck.len;
    if (max < n) {
        n = max;
    }
    if (n > 0x19000) {
        n = 0x19000;
    }
    MEM_Copy(ck.data, dst, n);
    sfadxt_PutDataChunk(sj, n, &ck);
    ctx->total += n;
    *out = n;
}

/* The step that lines a movie's sound up with its first picture. Sound and pictures in a file can start at slightly
   different times. In: `h`, the decoder; `buf`, `size`, the sound data in hand; `used`, where to put how many bytes
   were used up.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_AdjustSync
void sfadxt_AdjustSync(SfdPly *h, char *buf, int size, int *used) {
    SfdTim *ring = &h->tim;
    SfdAdxCtx *ctx;
    int nch;
    int rate;
    int atEnd;
    int found;
    int footer;
    int lo;
    int hi;
    int diff;
    int result;
    int total;
    int chunk;
    int back;
    int r;

    *used = 0;
    ctx = h->trn[3].hn.adxt;
    /* Step 1. Without the sound's details, or with no pictures to line up with, go straight to ordinary copying. */
    if (sfadxt_GetNchSfreq(h, &nch, &rate) != 0) {
        ctx->step = sfadxt_CopyData;
        return;
    }
    lo = SFTIM_GetAudioStartSample(ring, rate);
    if (lo < 0) {
        return;
    }
    if (SFSET_GetCond(h, SFD_COND_VIDEO) == 0) {
        SFTIM_SetStartTime(ring, lo, rate);
        ctx->step = sfadxt_CopyData;
        return;
    }
    /* Step 2. Find how many sound values lie between the sound's start and the first picture's. */
    hi = SFTIM_GetVideoStartSample(ring, rate, &atEnd);
    if (hi < 0) {
        return;
    }
    result = 0;
    SFTIM_SetStartTime(ring, hi, rate);
    diff = hi - lo - ctx->pos;
    /* Step 3 (sound starts early). Throw away whole blocks of sound until the first picture's time; if the sound
       track ends inside them, the movie has no sound to play. */
    if (diff >= 0) {
        total = (diff >> 5) * nch * 18;
        found = 0;
        if (total > 0) {
            chunk = size / (nch * 18) * nch * 18;
            chunk = chunk < total ? chunk : total;
            result = sfadxt_AdjDiscard(buf, chunk, &found);
            ctx->pos += result / (nch * 18) << 5;
            total -= chunk;
        }
        if (total <= 0 && atEnd != 0) {
            ctx->step = sfadxt_CopyData;
            found = ADXT_IsEndcode(buf, size, &footer);
        }
        if (found != 0) {
            SFSET_SetCond(h, SFD_COND_AUDIO, 0);
        }
    /* Step 3 (sound starts late). Put silence in front to fill the gap. */
    } else if (atEnd != 0) {
        back = -diff;
        back = back / 32 * 32;
        if (back > 0) {
            r = sfadxt_InsertSilence(h, nch, back);
            ctx->pos -= r;
            back -= r;
        }
        if (back <= 0) {
            ctx->step = sfadxt_CopyData;
        }
    }
    /* Step 4. Report the bytes used. */
    *used = result;
}

/* The second step of feeding a movie's sound: steps over the ADX header at the front of the sound data. Files made
   by tools older than version 1.08 have no header there, so the start of the first block is searched for. It waits
   until 288 bytes are in hand. The next step is lining up with the pictures.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_ExcludeHdr
void sfadxt_ExcludeHdr(SfdPly *h, char *buf, int size, int *used) {
    SfdAdxCtx *ctx;
    int len;
    int n;

    *used = 0;
    ctx = h->trn[3].hn.adxt;
    if (size < 288) {
        return;
    }
    if (ADXT_IsHeader(buf, size, &len) != 0) {
        n = len;
    } else if (SFHDS_GetMuxVerNum(h) < 108) {
        n = sfadxt_SearchAlign(h, buf, size) - buf;
    } else {
        n = 0;
    }
    *used = n;
    ctx->step = sfadxt_AdjustSync;
}

/* The first step of feeding a movie's sound: in files made by tools older than version 1.08, steps over the silent
   blocks at the front and counts the sound values they stood for. Newer files go straight to the next step.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_ExcludeSilence
void sfadxt_ExcludeSilence(SfdPly *h, char *buf, int size, int *used) {
    SfdAdxCtx *ctx;
    int pos;
    int nch;
    int rate;

    *used = 0;
    ctx = h->trn[3].hn.adxt;
    if (SFHDS_GetMuxVerNum(h) >= 108) {
        ctx->step = sfadxt_ExcludeHdr;
        return;
    }
    for (pos = 0; pos < size - 18; pos += 18) {
        if (memcmp(buf, sfadxt_silence, 18) != 0) {
            ctx->step = sfadxt_ExcludeHdr;
            break;
        }
        buf += 18;
    }
    *used = pos;
    if (sfadxt_GetNchSfreq(h, &nch, &rate) == 0) {
        ctx->pos += pos / (nch * 18) * 32;
    }
}

/* Marks the sound stage's output as ready once its input is ready and the sound player has sound waiting to play.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_ChkPrepFlg
void sfadxt_ChkPrepFlg(SfdPly *h) {
    SfdTrnSlot *sub = &h->trn[3];
    int sidx2 = sub->bufOut[0];
    int sidx = sub->bufIn;
    if (SFBUF_GetPrepFlg(h, sidx2) != 1 && SFBUF_GetPrepFlg(h, sidx) == 1 && sfadxt_IsPrepEnd(h) != 0) {
        SFBUF_SetPrepFlg(h, sidx2, 1);
    }
}

/* Says whether the sound player has sound ready and is in its "playing" state; the sound itself stays paused until
   the movie starts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_IsPrepEnd
int sfadxt_IsPrepEnd(SfdPly *h) {
    return ADXT_GetStat(h->trn[3].hn.adxt->adxt) == 3;
}

/* Gives the first piece of sound data waiting in the sound stage's input ring: where it is and how long.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_RingGetRead
int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size) {
    SfdBufStat stat;
    int ret = SFBUF_RingGetRead(h, h->trn[3].bufIn, &stat);
    *addr = stat.ck0.data;
    *size = stat.ck0.len;
    return ret;
}

/* Marks `n` bytes of the sound stage's input ring as used up.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_RingAddRead
int sfadxt_RingAddRead(SfdPly *h, int n) {
    int ret = SFBUF_RingAddRead(h, h->trn[3].bufIn, n);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

/* Notes a sound track's details (sampling rate, length, channels and data rate) in the movie's records, once the
   sound player has read them from the header.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_SetAdxtHd
void sfadxt_SetAdxtHd(SfdPly *h) {
    SfdRecAudio *info = sfadxt_GetHd(h);
    AdxtObj *adxt;
    int n;
    if (info != 0 && info->valid == 0) {
        adxt = h->trn[3].hn.adxt->adxt;
        if (sfadxt_IsEndDecinfo(adxt) != 0) {
            info->sfreq = ADXT_GetSfreq(adxt);
            info->nsmpl = ADXT_GetNumSmpl(adxt);
            info->nch = ADXT_GetNumChan(adxt);
            n = info->sfreq * info->nch * 9 / 16;
            info->unit = 1;
            info->valid = 1;
            info->time = n;
        }
    }
}

/* Tells the sound player how many rounds a second it gets, when that setting has changed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_SetSvrFreq
void sfadxt_SetSvrFreq(SfdPly *h) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    int value = SFSET_GetCond(h, 27);
    if (ctx->opt27 != value) {
        ctx->opt27 = value;
        ADXT_SetSvrFreq(adxt, value);
    }
}

/* Gives the movie's time by its sound: how far the sound has played. The time is never allowed to go backwards. Out:
   0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTime
int sfadxt_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *h = sfd;
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdTst *blk = &h->tim.tst;
    int nowTime;
    int nowUnit;
    if (SFTIM_ChkRegularTime(h, time, unit) == 0) {
        return 0;
    }
    if (h->stat == 4) {
        sfadxt_GetTimeTst(blk, adxt, &nowTime, &nowUnit);
        if (ctx->time < nowTime) {
            /* match: the unit is read before the time is stored; in the plain order the two change places */
            int newUnit = nowUnit;
            ctx->time = nowTime;
            ctx->unit = newUnit;
        }
    }
    *time = ctx->time;
    *unit = ctx->unit;
    return 0;
}

/* The sound stage's "stop": stops the sound player. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Stop
int SFADXT_Stop(SfdPly *h) {
    ADXT_Stop(h->trn[3].hn.adxt->adxt);
    return 0;
}

/* The sound stage's "pause". Mode 0 lets the sound carry on; 1 pauses it; 2, while paused, moves it on by one
   picture's worth of sound (for stepping through a movie picture by picture). Out: 0.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the rest is stored last, through carry; stored at once, 4 instructions change places.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Pause
int SFADXT_Pause(SfdPly *h, unsigned int mode) {
    SfdAdxCtx *ctx;
    AdxtObj *adxt;
    int size;
    int pos;
    int at;
    int carry;
    SfdRatio pair;
    ctx = h->trn[3].hn.adxt;
    adxt = ctx->adxt;
    switch (mode) {
    case 0:
        ctx->carry = 0;
        sfadxt_DoPause(h, 0);
        break;
    case 1:
        sfadxt_DoPause(h, 1);
        break;
    case 2:
        if (sfadxt_IsEndDecinfo(adxt) == 0) {
            break;
        }
        size = ADXT_GetSfreq(adxt);
        sfadxt_GetTimeOneFrmAudio(h, &pos, size);
        at = pos + ctx->carry;
        carry = at - ADXT_DiscardSmpl(adxt, at);
        pair.num = pos;
        pair.den = size;
        ctx->carry = carry;
        SFTST_GoNextFrame(&h->tim.tst, &pair);
        break;
    }
    return 0;
}

/* Holds a movie's sound back until the movie starts (1) or lets it go (0). A movie that the game has paused stays
   paused.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_WaitStart
void sfadxt_WaitStart(SfdPly *h, int value) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    SfdTst *blk = &h->tim.tst;
    AdxtObj *adxt;
    ctx->pause = value;
    adxt = ctx->adxt;
    if (value != 0 || h->pause != 1) {
        sfadxt_WtPause(adxt, blk, value);
    }
}

/* The sound stage's part of jumping to a new place in a movie. The sound data will now arrive without a header, so a
   header built from the known details is put in front, and the feeding steps start over. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Seek
int SFADXT_Seek(SfdPly *h) {
    SfdRecAudio *info;
    SfdAdxCtx *ctx;
    AdxtObj *adxt;
    info = sfadxt_GetHd(h);
    if (info == 0) {
        return 0;
    }
    ctx = h->trn[3].hn.adxt;
    adxt = ctx->adxt;
    if (ctx->started != 0) {
        return 0;
    }
    if (info->valid == 0) {
        return 0;
    }
    ADXT_InsertHdrSfa(adxt, info->nch, info->sfreq, info->nsmpl);
    ADXT_SetTimeOfst(adxt, 0);
    ctx->started = 1;
    ctx->step = sfadxt_ExcludeSilence;
    return 0;
}
