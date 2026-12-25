// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   Words used here: a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a
   header is the short description in front of each part of a movie (the whole movie, a group of pictures, one picture);
   the stream splitter (MPS) sorts the picture and sound packets of a movie file apart; error numbers starting 0xFF are
   CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define mpsdmx_Finish MPSGET_Finish
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mps.h"
#include "cri/mpsbits.h"

extern MpsWork *mps_work;

/* Copies out the last "pack" header a stream splitter read. (A movie file is a stream of small packs of picture and
   sound data; the stream splitter sorts them out. A pack header carries the movie's clock, the time the pack belongs
   to, and the data rate.) Runs while a movie plays, when the decoder reads the movie's details (sfmps_SetMvInf), and
   when it looks a movie file over first. In: `mps`, the splitter; `out`, where to put the header. Out: 0. A record
   that is not a valid splitter is reported as error 0xFF020201 (CRI's code for "bad splitter record"), and then the
   answer is whatever was left in place: the code gives no value on that path. The original was written that way, so
   the C keeps it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_GetPackHd
int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out)  {
    int result;

    result = MPSLIB_CheckHn(mps);
    if (result != 0) {
        MPSLIB_SetErr(0, 0xFF020201);
        return;
    }
    *out = mps->pack;
    return result;
}

int MPS_Destroy(MpsHn *mps);

/* Shuts the stream-splitting part down: gives back every splitter still in use, then ends the two helper parts that
   MPS_Init started, mpsutl and MPSGET (the code writes MPSGET_Finish by Digimon World 4's name for it,
   mpsdmx_Finish; the #define line at the top swaps our name in). Runs when the game shuts its movie player down after
   a movie (end_movie_playback, through the decoder's SFMPS_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_Finish
void MPS_Finish(void)  {
    MpsWork *work = mps_work;
    MpsHn *hn = work->hn;
    int nhn = work->nhn;
    int i;

    for (i = 0; i < nhn; i++) {
        MpsHn *mps = &hn[i];
        if (mps->stat != MPS_HN_FREE)
            MPS_Destroy(mps);
    }
    mpsutl_Finish();
    mpsdmx_Finish();
}

int MPSLIB_SetErr(MpsHn *mps, int code);

int MPSLIB_CheckHn(MpsHn *mps);

MpsHn *mpslib_SearchFreeHn(void);

/* Finds a stream splitter that is not in use. Runs from MPS_Create, when the game makes its movie player. Out: the
   splitter, or 0.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_SearchFreeHn
MpsHn *mpslib_SearchFreeHn(void)  {
    int nhn = mps_work->nhn;
    MpsHn *hn = mps_work->hn;
    int i;

    for (i = 0; i < nhn; i++) {
        if (hn[i].stat == MPS_HN_FREE) {
            return &hn[i];
        }
    }
    return 0;
}

int MPS_Destroy(MpsHn *mps);

/* Marks the three values of a pack header record (the MPEG-1 mark, the movie's clock and the data rate; see
   mpsdec_DecPackHd) as not read yet (-1). MPEG-1 and MPEG-2 are the two standard layouts of a movie file. Runs each
   time a splitter record is set up for a movie (mpslib_InitHn).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mpslib_InitPack(int *pack) {
    pack[0] = -1;
    pack[1] = -1;
    pack[2] = -1;
}

void UTY_MemsetDword(void *dst, int value, unsigned int count);
void MPSLIB_InitErrInf(void *inf);
void mpslib_InitSys(void *sys);
void mpslib_InitPket(void *pket);

/* Sets a stream splitter record up for use: clears the whole record (192 bytes, cleared four bytes at a time), marks
   it in use, empties its error record, sets its packet-length setting to 2 (each packet states its length in 2
   bytes; see mpsdec_DecPketHd), and marks all its header records as not read yet: the pack header, the last system
   header, the last system header of each of three kinds, and the last packet header. Runs from MPS_Create, when the
   game makes its movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
MpsHn *mpslib_InitHn(MpsHn *hn) {
    UTY_MemsetDword(hn, 0, sizeof(MpsHn) / 4);
    hn->stat = MPS_HN_USED;
    MPSLIB_InitErrInf(&hn->err);
    hn->pesSw = 2;
    mpslib_InitPack((int *)&hn->pack);
    mpslib_InitSys(&hn->sysHd);
    mpslib_InitSys(&hn->sysHdKind[0]);
    mpslib_InitSys(&hn->sysHdKind[1]);
    mpslib_InitSys(&hn->sysHdKind[2]);
    mpslib_InitPket(&hn->pes);
    return hn;
}

int MPSDEL_CheckDelim(unsigned char *p);
void mpsdec_DecPackHd(MpsPackHd *out, unsigned char *p, int *len);
void mpsdec_DecSysHd(MpsSysHd *out, unsigned char *p, int *len);
void mpsdec_DecPketHd(MpsPesInf *out, unsigned char *p, int *len, int mode);

/* Reads the header at a place in a movie file, whichever kind its marker (the 4 bytes 0, 0, 1 and a kind byte that
   start each header) says it is. Runs while a movie plays, for each header MPS_DecHd meets. In: `mps`, the splitter;
   `p`, the
   place; `unused`, the bytes in hand (not used); `len`, where to put how many bytes the header took; `kind`, where to
   put the marker's kind. Out: 1 for a pack or system header, 0 for a packet header or anything else.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int mpsdec_DecOneHd(MpsHn *mps, unsigned char *p, int unused, int *len, int *kind) {
    int ret;
    unsigned int k;

    *len = 0;
    k = MPSDEL_CheckDelim(p);
    *kind = k;
    ret = 0;
    switch (k) {
    case MPS_SC_PACK:
        ret = 1;
        mpsdec_DecPackHd(&mps->pack, p, len);
        break;
    case MPS_SC_SYSHDR:
        ret = 1;
        mpsdec_DecSysHd(&mps->sysHd, p, len);
        break;
    case MPS_SC_PES:
        mpsdec_DecPketHd(&mps->pes, p, len, mps->pesSw);
        break;
    }
    return ret;
}

/* Reads a "pack" header of a movie file (see MPS_GetPackHd): the movie's clock at this point and the data rate. Runs
   while a movie plays, for each pack. The clock is written as a binary number 33 digits (bits) long, one digit more
   than the processor holds at once; the code keeps it divided by 4, which fits. It also notes in scr[0] whether the
   file is in the older MPEG-1 layout (1) or MPEG-2 (0), the two standard movie layouts CRI's player reads. In: `out`,
   where to put the values; `p`, the header; `len`, where to put its length (12 bytes).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsdmx.c mpsdmx_ParsePack (the same bytes as this function, under the donor's name)
void mpsdec_DecPackHd(MpsPackHd *out, unsigned char *p, int *len) {
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned int prefix, scrHi, scrMid, scrLo, muxRate;

    BITS_INIT(p + 4, cur, nxt, bit, rp);
    BITS_GET2(prefix, cur, nxt, bit, rp);
    BITS_SKIP(2, cur, nxt, bit, rp);
    BITS_GET(scrHi, 3, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(scrMid, 15, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(scrLo, 15, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(muxRate, 22, cur, nxt, bit, rp);
    out->scr[0] = prefix == 0;
    out->scr[1] = (scrHi << 28) | (scrMid << 13) | (scrLo >> 2);
    out->muxRate = muxRate;
    *len = 12;
}

/* Reads a "system header" of a movie file: limits on its data rate and on how many sound and picture streams it has,
   and four yes-or-no marks: fixed data rate, "constrained" (within MPEG-1's usual limits), sound locked to the clock,
   pictures locked to the clock. The entries for individual streams are skipped. Runs while a movie plays, for each
   system header (most movies have one, at the start). In: `out`, where to put the values; `p`, the header; `len`,
   where to put its length.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsdmx.c mpsdmx_ParseSysHd (the same bytes as this function, under the donor's name)
void mpsdec_DecSysHd(MpsSysHd *out, unsigned char *p, int *len) {
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned char *end;
    unsigned char *next;

    BITS_INIT(p + 4, cur, nxt, bit, rp);
    BITS_GET(out->headerLength, 16, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(out->rateBound, 22, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(out->audioBound, 6, cur, nxt, bit, rp);
    BITS_GET1(out->fixedFlag, cur, nxt, bit, rp);
    BITS_GET1(out->cspsFlag, cur, nxt, bit, rp);
    BITS_GET1(out->audioLockFlag, cur, nxt, bit, rp);
    BITS_GET1(out->videoLockFlag, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(out->videoBound, 5, cur, nxt, bit, rp);
    BITS_SKIP(8, cur, nxt, bit, rp);
    /* Skip each stream's entry (3 bytes); every entry starts with the binary digit 1, so the loop runs while the next
       digit is 1. (The test is written this way because any other way changes the game's code.) */
    while (cur >> 31) {
        BITS_SKIP(24, cur, nxt, bit, rp);
    }
    /* The header's length: from p to the byte after the last one read (the reader `rp` always fetches 8 bytes ahead,
       so 8 comes off). If there is no marker there but a packet marker starts one byte later, the header is one byte
       longer. */
    end = (unsigned char *)rp + ((bit + 7) >> 3);
    next = end - 8;
    *len = next - p;
    if (MPSDEL_CheckDelim(next) == 0 && MPSDEL_CheckDelim(end - 7) == MPS_SC_PES) {
        *len += 1;
    }
}

/* Reads the header of one packet of a movie file: which stream it belongs to, how long it is, and its time stamps. In:
   `pes`, where to put the values; `pos`, the header; `len`, where to put the header's length; `pesSw`, 2 when the
   packet states its length in 2 bytes, otherwise in 4. Runs while a movie plays, for each packet.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsdmx.c mpsdmx_ParsePes (the same bytes as this function, under the donor's name)
void mpsdec_DecPketHd(MpsPesInf *pes, unsigned char *pos, int *len, int pesSw) {
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned int streamId, bufferBoundScale, bufferSizeBound, tsHi, tsMid, tsLo, peek;
    int streamKind, streamNo;
    int headerBase;
    unsigned char *end;

    /* Step 1. The stream number says what the packet carries: pictures (0xE0 to 0xEF), sound (0xC0 to 0xDF), private
       data, or padding. */
    BITS_INIT(pos + 3, cur, nxt, bit, rp);
    BITS_GET(streamId, 8, cur, nxt, bit, rp);
    pes->streamId = streamId;
    if (streamId - 0xE0 < 16) {
        streamKind = MPS_PES_VIDEO;
        streamNo = streamId - 0xE0;
    } else if (streamId - 0xC0 < 32) {
        streamKind = MPS_PES_AUDIO;
        streamNo = streamId - 0xC0;
    } else if (streamId == 0xBD) {
        streamKind = MPS_PES_PRIVATE;
        streamNo = 1;
    } else if (streamId == 0xBF) {
        streamKind = MPS_PES_PRIVATE;
        streamNo = 2;
    } else if (streamId == 0xBE) {
        streamKind = MPS_PES_PADDING;
        streamNo = 0;
    } else {
        streamKind = MPS_PES_OTHER;
        streamNo = 0;
    }
    pes->streamKind = streamKind;
    pes->streamNo = streamNo;
    /* Step 2. The packet's length. */
    if (pesSw == 2) {
        BITS_GET(pes->packetLength, 16, cur, nxt, bit, rp);
        headerBase = 6;
    } else {
        BITS_GET32(pes->packetLength, cur, nxt, bit, rp);
        headerBase = 8;
    }
    /* Padding and one kind of private packet have no more header. */
    if (streamId - 0xBE < 2) {
        *len = headerBase;
        pes->dataSize = pes->packetLength;
        return;
    }
    /* Step 3. Skip filler bytes; then an optional note of the waiting-area size the stream needs. */
    for (;;) {
        BITS_PEEK(peek, 8, cur, nxt, bit);
        if (peek != 0xFF) {
            break;
        }
        BITS_SKIP(8, cur, nxt, bit, rp);
    }
    BITS_PEEK(peek, 2, cur, nxt, bit);
    if (peek == 1) {
        BITS_SKIP(2, cur, nxt, bit, rp);
        BITS_GET1(bufferBoundScale, cur, nxt, bit, rp);
        BITS_GET(bufferSizeBound, 13, cur, nxt, bit, rp);
        /* The size is counted in units of 128 bytes, or of 1,024 bytes when the scale mark is set. */
        bufferSizeBound <<= 7;
        if (bufferBoundScale != 0) {
            bufferSizeBound <<= 3;
        }
        pes->stdBufferSize = bufferSizeBound;
    }
    /* Step 4. The time stamps: when to show (and, if given, when to decode) what the packet starts. Without stamps
       both are -1. */
    /* A stamp is a time on the movie's clock, a binary number 33 digits long, stored in three pieces (3, 15 and 15
       digits, each followed by one check digit). The code joins the pieces and keeps the stamp divided by 4, so it
       fits in one number. The 4 digits before say which stamps follow: 2 only the show time, 3 both. */
    BITS_PEEK(peek, 4, cur, nxt, bit);
    if (peek == 2) {
        BITS_SKIP(4, cur, nxt, bit, rp);
        BITS_GET(tsHi, 3, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsMid, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsLo, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        pes->pts = (tsHi << 28) | (tsMid << 13) | (tsLo >> 2);
        pes->dts = -1;
    } else if (peek == 3) {
        BITS_SKIP(4, cur, nxt, bit, rp);
        BITS_GET(tsHi, 3, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsMid, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsLo, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        pes->pts = (tsHi << 28) | (tsMid << 13) | (tsLo >> 2);
        BITS_SKIP(4, cur, nxt, bit, rp);
        BITS_GET(tsHi, 3, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsMid, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsLo, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        pes->dts = (tsHi << 28) | (tsMid << 13) | (tsLo >> 2);
    } else {
        BITS_SKIP(8, cur, nxt, bit, rp);
        pes->pts = -1;
        pes->dts = -1;
    }
    /* Step 5. Work out the header's length and how much data follows it. */
    end = (unsigned char *)rp + ((bit + 7) >> 3) - 8;
    *len = end - pos;
    pes->dataSize = pes->packetLength + headerBase - *len;
}

/* Reads the headers at the front of a stretch of movie-file data, one after another, and stops at the first packet.
   In: `mps`, the splitter; `pos`, `n`, the data; `len`, where to put how many bytes of headers were read; `flags`,
   where to put which kinds were seen. Runs while a movie plays, each time a stretch of the movie file comes in from
   the disc (sfmps_DecodeOneUnit), and when the decoder looks a movie file over first. Out: 0, or error 0xFF020301
   (CRI's number for "this record is not a splitter in use", from this function).
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpsdmx.c MPS_DecHd and mpsdmx_Decode (the same bytes as this function, under the donor's name)
int MPS_DecHd(MpsHn *mps, unsigned char *pos, int n, int *len, MpsScKind *flags) {
    int size;
    int kinds;
    int more;
    int kind;
    MpsSysHd *sysHd;

    *len = 0;
    *flags = 0;
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(0, 0xFF020301);
    }
    /* Read headers while pack or system headers keep coming. */
    while (n >= 4) {
        more = mpsdec_DecOneHd(mps, pos, n, &size, &kinds);
        pos += size;
        n -= size;
        *flags |= kinds;
        *len += size;
        if (more == 0) {
            break;
        }
    }
    /* A system header that was seen is also filed by what it describes: sound, pictures only, or neither. */
    if (*flags & MPS_SC_SYSHDR) {
        sysHd = &mps->sysHd;
        kind = 0;
        if (sysHd->audioBound == 0) {
            kind = (sysHd->videoBound != 0) ? 1 : 2;
        }
        mps->sysHdKind[kind] = *sysHd;
    }
    return 0;
}
