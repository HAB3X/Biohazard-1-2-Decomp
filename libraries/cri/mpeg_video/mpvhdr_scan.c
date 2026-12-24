// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhdr_scan.c */
/* CRI MPV movie decoder: reading a picture's headers and the user data between them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_DecPicHdr mpvhdec_DecPscSj
#define mpv_DecSeqHdr mpvhdec_DecShcSj
#define mpv_ReportError MPVERR_SetCode
#define mpv_StartLower MPVM2V_DecodePicAtr
#define mpvhook_SetUsrSj M2V_SetUsrSj
#define mpvhook_SetPicUsrBuf M2V_SetPicUsrBuf
#define mpvhook_DecodePicAtr M2V_DecodePicAtr
#define mpvhook_GetPicUsr M2V_GetPicUsr
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/stdlib_2.h"
#include "cri/mpvbits.h"

/* Opens the reader on src like BITS_INIT, then brings the bit position under 32. */
#define BITS_INIT_HDR(src, cur, nxt, pos, rp) \
    { \
        (rp) = (char *)((int)(src) & ~3); \
        (pos) = ((char *)(src) - (rp)) << 3; \
        BITS_LOAD(cur, rp); \
        BITS_LOAD(nxt, rp); \
        if ((pos) >= 32) { \
            (pos) -= 32; \
            (cur) = (nxt) << (pos); \
            BITS_LOAD(nxt, rp); \
        } else { \
            (cur) <<= (pos); \
        } \
    }

extern char mpv_tag_idcprec[]; /* "IDCPREC" */
extern char mpv_tag_stccode[]; /* "STCCODE" */

/* Sets, for one level of header, the pipe that user data found there is sent to and a function to call after. In:
   `mpv`, the picture decoder; `index`, the level; `sj`; `fn`, `obj`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_SetUsrSj
void MPV_SetUsrSj(MpvHn *mpv, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    M2vUsrSj *ent = &mpv->bufEnt[index];

    ent->sj = sj;
    ent->fn = fn;
    ent->obj = obj;
}

/* Gives the memory for picture user data and how many bytes it holds now. Either place to put an answer may be left
   out.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_GetPicUsr
void MPV_GetPicUsr(MpvHn *mpv, char **buf, int *len) {
    M2vPicUsr *usr = &mpv->picusr;

    if (buf != 0) {
        *buf = usr->buf;
    }
    if (len != 0) {
        *len = usr->len;
    }
}

int mpvhdec_GetCodec(MpvHn *mpv, SfdSjChunk *buf);
int mpvhdec_GetCurDelim(SfdSj *sj);
int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SfdSj *sj);
int mpv_DecSeqHdr(MpvHn *mpv, SfdSj *sj);
int mpvhdec_DecGscSj(MpvHn *mpv, SfdSj *sj);
int mpv_DecPicHdr(MpvHn *mpv, SfdSj *sj);
int mpvhdec_DecEscSj(MpvHn *mpv, SfdSj *sj, int type);
int mpvhdec_DecUdscSj(MpvHn *mpv, SfdSj *sj, int type);

/* Reads a movie's headers from a pipe up to where the next picture's own data begins. An MPEG-2 movie is handed to the
   installed header reader; an MPEG-1 movie is read here. In: `mpv`, the picture decoder; `sj`, the pipe. Out: 0, or an
   error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_DecodePicAtrSj
int MPV_DecodePicAtrSj(MpvHn *mpv, SfdSj *sj) {
    SfdSjChunk ck;
    SfdSjChunk head;
    int type;
    unsigned int kind;
    int err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020C);
    }
    /* Step 1. Look at the front of the data and decide which format the movie is in. */
    mpv->picusr.len = 0;
    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
    sj->vtbl->ungetChunk(sj, 1, &ck);
    head.data = ck.data;
    head.len = ck.len;
    if (mpvhdec_GetCodec(mpv, &head) == 2) {
        return mpv_StartLower(mpv, sj);
    }
    type = 0;
    /* Step 2. For each marker: stop at picture data; otherwise read the header of that kind (main header, group,
       picture, extension or user data). */
    for (;;) {
        err = mpvhdec_RecoverSj(mpv, -1, sj);
        if (err != 0) {
            return mpv_ReportError(mpv, err);
        }
        kind = mpvhdec_GetCurDelim(sj);
        if (kind == 0 || (kind & 3) != 0) {
            break;
        }
        switch (kind) {
        case 64:
            type = 64;
            mpv_DecSeqHdr(mpv, sj);
            break;
        case 8:
            type = 8;
            mpvhdec_DecGscSj(mpv, sj);
            break;
        case 4:
            type = 4;
            mpv_DecPicHdr(mpv, sj);
            break;
        case 16:
            mpvhdec_DecEscSj(mpv, sj, type);
            break;
        case 32:
            mpvhdec_DecUdscSj(mpv, sj, type);
            break;
        }
    }
    return 0;
}

/* Decides, once for each movie, whether it is in the older MPEG-1 format (1) or MPEG-2 (2): it is MPEG-2 when an
   extension follows straight after the main header. Out: the format, 0 while there is not enough data to tell.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_GetCodec
int mpvhdec_GetCodec(MpvHn *mpv, SfdSjChunk *buf) {
    char *p;
    int kind;

    if (mpv->strmType != 0) {
        return mpv->strmType;
    }
    p = MPV_SearchDelim(buf->data, buf->len, 64);
    if (p == 0) {
        return mpv->strmType;
    }
    p += 4;
    p = MPV_SearchDelim(p, buf->len - (p - buf->data), -1);
    if (p == 0) {
        return mpv->strmType;
    }
    kind = MPV_CheckDelim((unsigned char *)p);
    if (kind & 0x10) {
        mpv->strmType = 2;
    } else if (kind != 0) {
        mpv->strmType = 1;
    }
    return mpv->strmType;
}

int mpvhdec_DecSeqUdsc(MpvHn *mpv, char *buf, int size);

/* Handles one block of user data from an MPEG-1 movie's headers. In: `mpv`, the picture decoder; `data`, `len`, the
   block. Out: 0; -1 when the block's end was not found in the data; or an error from reading CRI's own tags.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_AnalyUd
int mpvhdec_AnalyUd(MpvHn *mpv, char *data, int len) {
    int result = 0;
    MpvUdLevel level = mpv->usrDatLevel;
    int i;
    int incomplete;
    SfdSjChunk ck;
    SfdSjChunk ck2;
    SfdSj *sj;
    int n;

    /* Step 1. Find where the block ends: at the next marker. */
    for (i = 4; i < len - 3; i++) {
        if (MPV_CheckDelim((unsigned char *)(data + i)) != 0) {
            break;
        }
    }
    incomplete = -1;
    if (i != len - 3) {
        incomplete = 0;
    }
    /* Step 2. User data at the top level may carry CRI's own settings: read them. */
    if (level == MPV_UDLVL_SEQ) {
        result = mpvhdec_DecSeqUdsc(mpv, data, i);
    }
    /* Step 3. Copy the block into the pipe set for this header level (in two pieces when the pipe's room is split) and
       call the registered function. */
    sj = mpv->bufEnt[level].sj;
    if (sj != 0) {
        sj->vtbl->getChunk(sj, 0, i, &ck);
        memcpy(ck.data, data, ck.len);
        sj->vtbl->putChunk(sj, 1, &ck);
        if (ck.len < i) {
            sj->vtbl->getChunk(sj, 0, i - ck.len, &ck2);
            memcpy(ck2.data, data + ck.len, ck2.len);
            sj->vtbl->putChunk(sj, 1, &ck2);
        }
        if (mpv->bufEnt[level].fn != 0) {
            mpv->bufEnt[level].fn(mpv->bufEnt[level].obj, level);
        }
    }
    /* Step 4. A picture's user data is also copied into the picture's own memory. */
    if (level == 3) {
        if (mpv->picusr.buf != 0) {
            n = mpv->picusr.size;
            if (i < n) {
                n = i;
            }
            mpv->picusr.len = n;
            memcpy(mpv->picusr.buf, data, n);
        }
    }
    if (result != 0) {
        return result;
    }
    return incomplete;
}

/* Looks through a block of top-level user data for two settings CRI's movie tools leave there as text: "IDCPREC", a
   precision switch, and "STCCODE", three numbers of a time code. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpv_ScanUsrTags (the same bytes as this function, under the donor's name)
int mpvhdec_DecSeqUdsc(MpvHn *mpv, char *buf, int size) {
    int n = size - 4;
    char *base = buf + 4;
    int i;
    char *p;

    for (i = 0; i < n; ) {
        p = base + i;
        i++;
        if (strncmp(p, mpv_tag_idcprec, 7) == 0) {
            mpv->idcPrec = atoi(p + 16) != 0 ? 3 : 0;
        }
        if (strncmp(p, mpv_tag_stccode, 7) == 0) {
            mpv->stc[0] = atoi(p + 16);
            mpv->stc[1] = atoi(p + 24);
            mpv->stc[2] = atoi(p + 32);
        }
        if (MPV_CheckDelim((unsigned char *)p) != 0) {
            break;
        }
    }
    return 0;
}

/* Moves on through a pipe of movie data to the next marker of a wanted kind. If the game has asked for a picture to be
   skipped, that request is counted first. In: `mpv`, the picture decoder; `mask`, the kinds wanted; `sj`, the pipe.
   Out: 0 when a marker was reached; -2 or -3 when the data ran out, by one of the decoder's settings.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_RecoverSj
int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SfdSj *sj) {
    MpvErrObj *err = &mpv->err;
    int has = mpv->cond[1];
    int result;
    int kind;

    if (mpv->skipReq != 0) {
        mpv->skipReq = 0;
        mpv->skipCnt += 1;
        err->skipReqCnt += 1;
        if (has == 0) {
            return -2;
        }
        err->skipPicCnt += 1;
    }
    result = (has == 0) ? -2 : -3;
    do {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & mask) {
            result = 0;
            break;
        }
    } while (MPV_MoveChunk(sj, 1, 4) == 4);
    return result;
}

/* Steps over one header extension in an MPEG-1 movie without reading it, and moves on to the next marker. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_DecEscSj
int mpvhdec_DecEscSj(MpvHn *mpv, SfdSj *sj, int type) {
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    char *base;
    char *end;
    int bits;

    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    base = (char *)((int)ck->data & ~3);
    bits = (ck->data - base) * 8;
    base += 8;
    if (bits >= 32) {
        bits -= 32;
        base += 4;
    }
    mpv->bitOfs = bits & 7;
    end = base + ((bits - (bits & 7) + 7) >> 3);
    end -= 4;
    SJ_SplitChunk(ck, end - ck->data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    MPV_GoNextDelimSj(sj);
    return 0;
}

/* Takes one block of user data off a pipe of movie data, after handing it to mpvhdec_AnalyUd, and moves on to the next
   marker. Out: mpvhdec_AnalyUd's result.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_DecUdscSj
int mpvhdec_DecUdscSj(MpvHn *mpv, SfdSj *sj, int type) {
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    char *base;
    char *end;
    int bits;
    int ret;

    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    base = (char *)((int)ck->data & ~3);
    bits = (ck->data - base) * 8;
    base += 8;
    if (bits >= 32) {
        bits -= 32;
        base += 4;
    }
    ret = mpvhdec_AnalyUd(mpv, ck->data, mpv->chunk.len);
    mpv->bitOfs = bits & 7;
    end = base + ((bits - (bits & 7) + 7) >> 3);
    end -= 4;
    SJ_SplitChunk(ck, end - ck->data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    MPV_GoNextDelimSj(sj);
    return ret;
}

void mpv_GetLowerInf(MpvHn *hn);

/* Has the installed movie header reader read an MPEG-2 movie's headers up to the next picture, and copies what it
   found into the picture decoder's record. Out: 0, or -1 when no reader is installed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpv_StartLower (the same bytes as this function, under the donor's name)
int MPVM2V_DecodePicAtr(MpvHn *hn, SfdSj *sj) {
    M2vUsrSj *ent;
    int i;

    if (mpvhook_IsInstalled() != 0) {
        /* Pass the user-data pipes and the picture user-data memory down to the reader. */
        for (i = 0, ent = hn->bufEnt; i < 4; i++) {
            mpvhook_SetUsrSj(hn->lower, i, ent->sj, ent->fn, ent->obj);
            ent++;
        }
        mpvhook_SetPicUsrBuf(hn->lower, hn->picusr.buf, hn->picusr.size);
        /* Read the headers, then fetch the results. */
        mpvhook_DecodePicAtr(hn->lower, sj);
        mpvhook_GetPicUsr(hn->lower, 0, &hn->picusr.len);
        mpv_GetLowerInf(hn);
        return 0;
    }
    return -1;
}

/* Copies what the movie header reader found into the picture decoder's record: the picture's details, the data rate,
   the waiting-area size (in units of 2,048 bytes) and delay, and the group's two marks.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpv_GetLowerInf
void mpv_GetLowerInf(MpvHn *hn) {
    M2vPicAtr inf;
    int bitRate;
    int vbvSize, vbvDelay, reserved;
    int closedGop, brokenLink;

    M2V_GetPicAtr(hn->lower, &inf);
    M2V_GetBitRate(hn->lower, &bitRate);
    M2V_GetVbvBufSiz(hn->lower, &vbvSize, &vbvDelay, &reserved);
    M2V_GetLinkFlg(hn->lower, &closedGop, &brokenLink);
    /* member by member, as the game's code does: a struct assignment copies doublewords */
    hn->picInf.horizontal_size = inf.horizontal_size;
    hn->picInf.vertical_size = inf.vertical_size;
    hn->picInf.mb_width = inf.mb_width;
    hn->picInf.mb_height = inf.mb_height;
    hn->picInf.frame_rate_code = inf.frame_rate_code;
    hn->picInf.temporal_reference = inf.temporal_reference;
    hn->picInf.picture_coding_type = inf.picture_coding_type;
    hn->picInf.drop_frame_flag = inf.drop_frame_flag;
    hn->picInf.time_code_hours = inf.time_code_hours;
    hn->picInf.time_code_minutes = inf.time_code_minutes;
    hn->picInf.time_code_seconds = inf.time_code_seconds;
    hn->picInf.time_code_pictures = inf.time_code_pictures;
    hn->picInf.gsc_count = inf.gsc_count;
    hn->picInf.shc_count = inf.shc_count;
    hn->picInf.picture_structure = inf.picture_structure;
    hn->picInf.chroma_format = inf.chroma_format;
    hn->picInf.progressive_frame = inf.progressive_frame;
    hn->picInf.top_field_first = inf.top_field_first;
    hn->picInf.repeat_first_field = inf.repeat_first_field;
    hn->picInf.rsv[0] = inf.rsv[0];
    hn->picInf.rsv[1] = inf.rsv[1];
    hn->bitRate = bitRate;
    hn->vbvBufferSize = vbvSize / 2048;
    hn->vbvDelay = vbvDelay;
    hn->closedGop = closedGop;
    hn->brokenLink = brokenLink;
}

/* Reads the header of a group of pictures in an MPEG-1 movie: its time code and the two marks "stands alone" and "cut
   off by an edit". The header is then handed back to the pipe as used. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_DecGscSj
int mpvhdec_DecGscSj(MpvHn *mpv, SfdSj *sj) {
    M2vPicAtr *inf = &mpv->picInf;
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    unsigned int cur, nxt;
    unsigned int val;
    int bit;
    char *rp;
    char *end;

    mpv->usrDatLevel = MPV_UDLVL_GOP;
    inf->gsc_count++;
    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    BITS_INIT_HDR(ck->data, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp);
    BITS_GET(val, 25, cur, nxt, bit, rp);
    inf->time_code_pictures = val & 0x3F;
    val >>= 6;
    inf->time_code_seconds = val & 0x3F;
    val >>= 7;
    inf->time_code_minutes = val & 0x3F;
    val >>= 6;
    inf->time_code_hours = val & 0x1F;
    inf->drop_frame_flag = val >> 5;
    BITS_GET1(mpv->closedGop, cur, nxt, bit, rp);
    BITS_GET1(mpv->brokenLink, cur, nxt, bit, rp);
    mpv->bitOfs = bit & 7;
    end = rp + ((bit - (bit & 7) + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    return 0;
}

/* Reads the main header of an MPEG-1 movie: picture size, shape code, frame rate, data rate and waiting-area size.
   Detail tables are read past. The size in 16-by-16 blocks is worked out. The header is then handed back to the pipe
   as used. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpv_DecSeqHdr
int mpv_DecSeqHdr(MpvHn *mpv, SfdSj *sj) {
    M2vPicAtr *inf = &mpv->picInf;
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    unsigned int cur, nxt;
    unsigned int val;
    int bit;
    char *rp;
    char *end;
    int i;

    mpv->usrDatLevel = MPV_UDLVL_SEQ;
    inf->shc_count++;
    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    BITS_INIT_HDR(ck->data, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp);
    BITS_GET(inf->horizontal_size, 12, cur, nxt, bit, rp);
    BITS_GET(inf->vertical_size, 12, cur, nxt, bit, rp);
    BITS_GET(mpv->pelAspectRatio, 4, cur, nxt, bit, rp);
    BITS_GET(val, 4, cur, nxt, bit, rp);
    inf->frame_rate_code = val;
    BITS_GET(mpv->bitRate, 18, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(mpv->vbvBufferSize, 10, cur, nxt, bit, rp);
    BITS_GET1(mpv->constrainedParams, cur, nxt, bit, rp);
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val != 0) {
        for (i = 63; i >= 0; i--) {
            BITS_GET(val, 8, cur, nxt, bit, rp);
        }
    }
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val != 0) {
        for (i = 63; i >= 0; i--) {
            BITS_GET(val, 8, cur, nxt, bit, rp);
        }
    }
    inf->mb_width = (inf->horizontal_size + 15) >> 4;
    inf->mb_height = (inf->vertical_size + 15) >> 4;
    mpv->lastMbAddr = inf->mb_height * inf->mb_width - 1;
    mpv->bitOfs = bit & 7;
    end = rp + ((bit - (bit & 7) + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    return 0;
}

/* Reads a picture's header in an MPEG-1 movie: its number in display order, its kind, the delay, and for pictures
   built from others the ranges of movement. Out: 0, or -3 when the header runs past the data in hand.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpv_DecPicHdr
int mpv_DecPicHdr(MpvHn *mpv, SfdSj *sj) {
    M2vPicAtr *inf = &mpv->picInf;
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    unsigned int cur, nxt;
    unsigned int val;
    int bit;
    char *rp;
    int type;
    int rSize;
    MpvMotionRange *range;
    char *q;
    char *end;

    mpv->usrDatLevel = MPV_UDLVL_PIC;
    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    BITS_INIT_HDR(ck->data, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp);
    /* Step 1. The picture's number, kind and delay. */
    BITS_GET(inf->temporal_reference, 10, cur, nxt, bit, rp);
    BITS_GET(val, 3, cur, nxt, bit, rp);
    inf->picture_coding_type = val;
    BITS_GET(mpv->vbvDelay, 16, cur, nxt, bit, rp);
    type = inf->picture_coding_type;
    /* Step 2. The movement range from the earlier picture, and for B pictures from the later one too. */
    if (type == 2 || type == 3) {
        range = &mpv->fwd;
        BITS_GET1(range->fullPel, cur, nxt, bit, rp);
        BITS_GET(rSize, 3, cur, nxt, bit, rp);
        range->rSize = --rSize;
        range->shift = 27 - rSize;
        range->f = 1 << rSize;
    }
    if (type == 3) {
        range = &mpv->bwd;
        BITS_GET1(range->fullPel, cur, nxt, bit, rp);
        BITS_GET(rSize, 3, cur, nxt, bit, rp);
        range->rSize = --rSize;
        range->shift = 27 - rSize;
        range->f = 1 << rSize;
    }
    mpv->mcFunc[0] = mpv->mcFunc[2];
    /* Step 3. Skip optional extra bytes. */
    for (;;) {
        val = cur >> 31;
        if (val == 0) {
            BITS_SKIP(1, cur, nxt, bit, rp);
            break;
        }
        BITS_SKIP(9, cur, nxt, bit, rp);
        q = rp + ((bit + 7) >> 3) - 8;
        if (mpv->chunk.len <= q - mpv->chunk.data) {
            return -3;
        }
    }
    /* Step 4. Hand the header back to the pipe as used. */
    mpv->bitOfs = bit & 7;
    end = rp + ((bit - (bit & 7) + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    return 0;
}
