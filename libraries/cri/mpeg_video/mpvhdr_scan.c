// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhdr_scan.c */
/* CRI MPV movie decoder: reading a picture's headers and the user data between them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a header is the short
   description in front of each part of a movie (the whole movie, a group of pictures, one picture); user data is the
   movie maker's own data, stored between the headers; a macroblock is a square of 16 by 16 dots of a picture; the
   picture decoder (MPV) unpacks a movie's pictures; error numbers starting 0xFF are CRI's (listed in
   libraries/README.md).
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

/* This file reads the headers of a movie for the picture decoder (MPV). A movie is a run of headers and pictures;
   each header starts with a marker, the bytes 0, 0, 1 and one byte saying which header it is. Headers come in three
   levels: the movie's main header, a group of pictures, and one picture. MPEG-1 is the older movie format and is read
   here; MPEG-2, the newer one, adds extension headers and is handed to the MPEG-2 decoder, M2V (m2vhdec_scan.c).
   User data is the movie maker's own data between headers. Movie data comes through a pipe (CRI's SJ, a queue of
   data between parts of the library). */

/* The marker kinds MPV_CheckDelim and mpvhdec_GetCurDelim give (as in include/cri/MpvHandle.h). */
#ifndef MPV_DLM_PSC
#define MPV_DLM_SLICE 0x03  /* the start of a picture's own data */
#define MPV_DLM_PSC 0x04    /* a picture */
#define MPV_DLM_GSC 0x08    /* a group of pictures */
#define MPV_DLM_ESC 0x10    /* an extension */
#define MPV_DLM_UDSC 0x20   /* user data */
#define MPV_DLM_SHC 0x40    /* the movie's main header */
#endif

/* mpv->strmType, the movie's format. */
#define MPV_STRM_MPEG1 1
#define MPV_STRM_MPEG2 2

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

/* Sets where the movie maker's own data (user data) found at one header level goes: into the pipe `sj`, with `fn`
   called after each block (and handed `obj`, a value of the caller's own). In: `mpv`, the picture decoder's record;
   `index`, the level (1 the main header, 2 a group, 3 a picture; 0 has no header of its own, and the decoder never
   fills it). Runs when the game makes its movie player (mpvlib_InitHn clears all four levels) and when the movie
   decoder sets where a movie's user data goes (SFD_SetVideoUsrSj).
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_SetUsrSj
void MPV_SetUsrSj(MpvHn *mpv, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    M2vUsrSj *ent = &mpv->bufEnt[index];

    ent->sj = sj;
    ent->fn = fn;
    ent->obj = obj;
}

/* Gives the memory that holds the last picture's user data (the movie maker's own data), and how many bytes it holds.
   Runs while a movie plays, as the movie decoder reads each picture's details (sfmpv_DecodePicAtr). In: `buf`, `len`,
   where to put the two answers; either may be 0 when that answer is not wanted.
   Name: from Digimon World 4's decomp (CRI's own name).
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

/* Reads a movie's headers up to where the next picture's own data begins. An MPEG-2 movie is handed to the MPEG-2
   decoder (when its table of functions has been filled at start-up); an MPEG-1 movie is read here. The movie player
   runs it before each picture, while a movie plays. In: `mpv`, the picture decoder's record; `sj`, the pipe the
   movie data comes through. Out: 0; error
   0xFF03020C when the record is not a decoder in use; or the error mpvhdec_RecoverSj gives.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    if (mpvhdec_GetCodec(mpv, &head) == MPV_STRM_MPEG2) {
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
        if (kind == 0 || (kind & MPV_DLM_SLICE) != 0) {
            break;
        }
        switch (kind) {
        case MPV_DLM_SHC:
            type = MPV_DLM_SHC;
            mpv_DecSeqHdr(mpv, sj);
            break;
        case MPV_DLM_GSC:
            type = MPV_DLM_GSC;
            mpvhdec_DecGscSj(mpv, sj);
            break;
        case MPV_DLM_PSC:
            type = MPV_DLM_PSC;
            mpv_DecPicHdr(mpv, sj);
            break;
        case MPV_DLM_ESC:
            mpvhdec_DecEscSj(mpv, sj, type);
            break;
        case MPV_DLM_UDSC:
            mpvhdec_DecUdscSj(mpv, sj, type);
            break;
        }
    }
    return 0;
}

/* Decides, once for each movie, which format it is in (the "codec", the way its pictures are packed): the older
   MPEG-1 (1) or MPEG-2 (2). It is MPEG-2 when an extension header follows straight after the main header. Out: the
   format, 0 while there is not enough data to tell. Runs before each picture, as MPV_DecodePicAtrSj starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_GetCodec
int mpvhdec_GetCodec(MpvHn *mpv, SfdSjChunk *buf) {
    char *p;
    int kind;

    if (mpv->strmType != 0) {
        return mpv->strmType;
    }
    /* Find the main header, then the marker after it. */
    p = MPV_SearchDelim(buf->data, buf->len, MPV_DLM_SHC);
    if (p == 0) {
        return mpv->strmType;
    }
    p += 4;
    p = MPV_SearchDelim(p, buf->len - (p - buf->data), -1);
    if (p == 0) {
        return mpv->strmType;
    }
    kind = MPV_CheckDelim((unsigned char *)p);
    if (kind & MPV_DLM_ESC) {
        mpv->strmType = MPV_STRM_MPEG2;
    } else if (kind != 0) {
        mpv->strmType = MPV_STRM_MPEG1;
    }
    return mpv->strmType;
}

int mpvhdec_DecSeqUdsc(MpvHn *mpv, char *buf, int size);

/* Handles one block of user data (the movie maker's own data) from an MPEG-1 movie's headers. In: `mpv`, the picture
   decoder's record; `data`, the block; `len`, the bytes in hand. Out: 0, or -1 when the block's end was not found in
   the data. (The result of reading CRI's settings is also passed on, but mpvhdec_DecSeqUdsc always gives 0.) Runs
   while a movie plays, for each block of user data (mpvhdec_DecUdscSj).
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    /* Step 2. User data at the main header may carry settings CRI's movie tools leave there: read them. */
    if (level == MPV_UDLVL_SEQ) {
        result = mpvhdec_DecSeqUdsc(mpv, data, i);
    }
    /* Step 3. Copy the block into the pipe set for this header level (MPV_SetUsrSj) and call the function given with
       it. The pipe's free room can wrap round from its end to its start, so the block may go in two pieces. */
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
    if (level == MPV_UDLVL_PIC) {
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

/* Looks through the user data at a movie's main header for two settings CRI's movie tools leave there as text: after
   "IDCPREC", how exactly each block's average brightness was stored (any value but 0 sets the decoder's precision to
   3, the finest of MPEG's four steps, for the smoothest shading; else 0, the coarsest); after "STCCODE", three numbers
   of a time code. Each value sits 16 bytes after the start of its name, and the time code's three numbers 8 bytes
   apart. Runs while a movie plays, when user data follows the main header (mpvhdec_AnalyUd). Out: 0.
   Name: from Monster Hunter's symbol table (CRI's own name); Digimon World 4's decomp calls the same code
   mpv_ScanUsrTags.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpv_ScanUsrTags (DW4's name; Outbreak's symbol list names this function mpvhdec_DecSeqUdsc)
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

/* Moves on through the movie data to the next marker of a wanted kind. In: `mpv`, the picture decoder's record;
   `mask`, the marker kinds wanted, added together (-1 for any); `sj`, the pipe. Out: 0 when such a marker was reached;
   otherwise -2 when the decoder's setting 1 is off, -3 when it is on (what the setting is called is not known yet).
   If the game has asked for a picture to be skipped, the request is counted first; with setting 1 off, the function
   then gives -2 at once without moving on. Runs while a movie plays, before each header MPV_DecodePicAtrSj reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Steps over one extension header found in a movie read as MPEG-1, without reading it, and moves on to the next
   marker. Runs while a movie plays, when MPV_DecodePicAtrSj meets an extension header. In: `type`, the kind of the
   last header (not used). Out: 0.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_DecEscSj
int mpvhdec_DecEscSj(MpvHn *mpv, SfdSj *sj, int type) {
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    char *base;
    char *end;
    int bits;

    /* Take all the data in hand and work out where the 4-byte marker ends. The library's reader of binary digits
       works on memory in steps of 4 bytes, starting at a place that is a multiple of 4, and always has the next 8
       bytes fetched; these lines repeat its sum to find the place just after the marker. */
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
    /* Hand the part up to there back to the pipe as used, keep the rest, and move on to the next marker. */
    SJ_SplitChunk(ck, end - ck->data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    MPV_GoNextDelimSj(sj);
    return 0;
}

/* Handles one block of user data (the movie maker's own data) in the movie data: passes it on to where the game asked
   for it (mpvhdec_AnalyUd), marks it as used, and moves on to the next marker. In: `type`, the kind of the last
   header (not used). Runs while a movie plays, when MPV_DecodePicAtrSj meets user data. Out: 0, or -1 when the
   block's end was not in the data in hand.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

    /* Take all the data in hand and work out where the 4-byte marker ends (the same sum as in mpvhdec_DecEscSj). */
    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    base = (char *)((int)ck->data & ~3);
    bits = (ck->data - base) * 8;
    base += 8;
    if (bits >= 32) {
        bits -= 32;
        base += 4;
    }
    /* Pass the block on, then mark the part up to there as used and move on to the next marker. */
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

/* For an MPEG-2 movie: has the MPEG-2 decoder (M2V) read the headers up to the next picture, and copies what it found
   into the picture decoder's record. The picture decoder reaches M2V through a table of M2V's functions filled at
   start-up (mpv_InstallHooks; a "hook" is CRI's word for one entry of that table). Runs before each picture of an
   MPEG-2 movie, from MPV_DecodePicAtrSj. Out: 0, or -1 when the table has not been filled.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Copies what the MPEG-2 decoder found into the picture decoder's record: the picture's details, the data rate, the
   size of the decoder's waiting area (the VBV buffer, how much data must arrive before a picture can be shown; kept
   in units of 2,048 bytes) and how long the picture waits there, and the group's two marks (see mpvhdec_DecGscSj).
   Runs before each picture of an MPEG-2 movie, from MPVM2V_DecodePicAtr.
   Name: from Digimon World 4's decomp (CRI's own name).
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
    /* Copy the picture's details one by one. (Copying the whole record in one go would change the game's code.) */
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

/* Reads the header of a group of pictures (a run of pictures that starts with a whole one) in an MPEG-1 movie: its
   time code and two marks: "closed" (its pictures need no picture from the group before) and "broken link" (an edit
   cut off the pictures they were built from). The header is then marked as used. Runs while a movie plays, at each
   group of pictures (MPV_DecodePicAtrSj). Out: 0.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    /* The time code: 25 binary digits read at once and then taken apart from the low end: pictures (6 digits),
       seconds (6), one check digit (passed over), minutes (6), hours (5), and on top the "drop frame" mark. */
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
    /* Mark the header as used: the place after the last digit read, rounded up to a whole byte (the reader always
       has 8 bytes fetched ahead, so 8 come off). */
    mpv->bitOfs = bit & 7;
    end = rp + ((bit - (bit & 7) + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    return 0;
}

/* Reads the main header of an MPEG-1 movie: picture size in dots, the dot shape code (MPEG's number for how wide each
   dot is against its height), frame rate code, data rate and the size of the decoder's waiting area (the VBV buffer).
   The two detail tables it may carry (quantiser matrices: how finely each part of a block was stored) are read past.
   It works out the size in macroblocks (16 by 16 dots) and the number of the last macroblock. The header is then
   marked as used. Runs while a movie plays, at each main header (MPV_DecodePicAtrSj). Out: 0.
   Name: from Digimon World 4's decomp; the game's symbol list calls the same code mpvhdec_DecShcSj (the #define line
   at the top of the file swaps that name in).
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
    /* Step 1. Read the marker, then the values (the number in each line is how many binary digits the value takes;
       one check digit is passed over). */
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
    /* Step 2. Each detail table present (marked by the digit 1 before it) is 64 values of one byte each, read and
       thrown away. */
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
    /* Step 3. The size in macroblocks, rounded up (>> 4 divides by 16), and the last macroblock's number. */
    inf->mb_width = (inf->horizontal_size + 15) >> 4;
    inf->mb_height = (inf->vertical_size + 15) >> 4;
    mpv->lastMbAddr = inf->mb_height * inf->mb_width - 1;
    /* Step 4. Mark the header as used (as in mpvhdec_DecGscSj). */
    mpv->bitOfs = bit & 7;
    end = rp + ((bit - (bit & 7) + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    return 0;
}

/* Reads a picture's header in an MPEG-1 movie: its number in display order; its kind: I (stored whole), P (built from
   an earlier picture) or B (built from an earlier and a later one); how long it waits in the decoder before it is
   shown; and, for P and B pictures, how far the parts taken from other pictures may move. Runs while a movie plays,
   at each picture (MPV_DecodePicAtrSj). Out: 0, or -3 when the header runs past the data in hand.
   Name: from Digimon World 4's decomp; the game's symbol list calls the same code mpvhdec_DecPscSj (the #define line
   at the top of the file swaps that name in).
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
    /* Step 2. The movement range from the earlier picture (P and B), and for B pictures from the later one too. The
       header gives a size code from 1 to 7; the larger it is, the further a part may move. The decoder keeps three
       numbers made from it, ready for working out movements later: the code less 1, 27 less that, and the scale (2
       multiplied by itself that many times: 1, 2, 4 ... 64). */
    if (type == M2V_PICTYPE_P || type == M2V_PICTYPE_B) {
        range = &mpv->fwd;
        BITS_GET1(range->fullPel, cur, nxt, bit, rp);
        BITS_GET(rSize, 3, cur, nxt, bit, rp);
        range->rSize = --rSize;
        range->shift = 27 - rSize;
        range->f = 1 << rSize;
    }
    if (type == M2V_PICTYPE_B) {
        range = &mpv->bwd;
        BITS_GET1(range->fullPel, cur, nxt, bit, rp);
        BITS_GET(rSize, 3, cur, nxt, bit, rp);
        range->rSize = --rSize;
        range->shift = 27 - rSize;
        range->f = 1 << rSize;
    }
    /* The decoder keeps a short list of functions that move parts of earlier pictures into place; copy the third into
       the first place of the list (which picture kind each place serves is not known yet). */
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
    /* Step 4. Mark the header as used (as in mpvhdec_DecGscSj). */
    mpv->bitOfs = bit & 7;
    end = rp + ((bit - (bit & 7) + 7) >> 3) - 8;
    SJ_SplitChunk(ck, end - mpv->chunk.data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    return 0;
}
