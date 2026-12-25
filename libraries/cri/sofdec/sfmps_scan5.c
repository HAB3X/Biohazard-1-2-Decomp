// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan5.c */
/* CRI Sofdec stream splitter: the main loop, one unit (headers and a packet) at a time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define MPS_GetPesInf MPS_GetPketHd
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"

enum {
    SFD_STAT_PREP = 2
};

int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *avail);
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int total);
int sfmps_RingAddRead(SfdPly *hn, int len);
int sfmps_GetTermDst(SfdPly *hn);
void sfmps_ProcPrep(SfdPly *hn);
void sfmps_ChkPrepFlg(SfdPly *hn);
void sfmps_AdjustAvPlay(SfdPly *hn);
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);
void sfmps_SetMvInf(SfdPly *hn);
void sfmps_UpdateOther(SfdPly *hn);
int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);
int sfmps_ChkSupply(SfdPly *hn, unsigned char *addr, int len, int total);
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len);
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);
void sfmps_Concat(void *hn);

/* Takes the movie file apart one unit after another until the input runs dry, an output is full, or a unit fails. (A
   unit is the headers at one place in the file and the packet after them.) The count of bytes taken stops below
   0x7FFFFFFF, the largest number. Out: 0, or an error.
   Runs over and over while a movie plays (sfmps_ExecServerSub).
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp, from another build, calls the same bytes
   sfmps_Demux).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_Demux (the same bytes as this function, under the donor's name)
int sfmps_DecodeSomeUnit(SfdPly *hn) {
    int ret = 0;
    int total = 0;
    int limit = hn->cre.unit;
    unsigned char *addr;
    int len;
    int avail;
    int used;

    while (total < 0x7FFFFFFF) {
        ret = sfmps_RingGetRead(hn, &addr, &len, limit, &avail);
        if (ret != 0) {
            break;
        }
        ret = sfmps_DecodeOneUnit(hn, addr, len, &used, avail);
        if (ret != 0 || used == 0) {
            break;
        }
        ret = sfmps_RingAddRead(hn, used);
        if (ret != 0) {
            break;
        }
        total += used;
    }
    return ret;
}

/* One turn of the splitter: takes apart what has arrived, and, while the movie is getting ready (state 2), brings its
   marks and details up to date. Nothing is done once its outputs have had their last data.
   Runs over and over while a movie plays (SFMPS_ExecServer).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_ExecServerSub
int sfmps_ExecServerSub(SfdPly *hn) {
    int ret;

    if (sfmps_GetTermDst(hn) == 1) {
        return 0;
    }
    ret = sfmps_DecodeSomeUnit(hn);
    if (hn->stat == SFD_STAT_PREP) {
        sfmps_ProcPrep(hn);
    }
    return ret;
}

/* Marks `len` bytes of the splitter's input area (the area that feeds stage 1, the splitter) as used up. Out: 0, or an
   error.
   Runs while a movie plays, after each piece of the file is sorted (sfmps_DecodeSomeUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfmps_2_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_RingAddRead
int sfmps_RingAddRead(SfdPly *hn, int len) {
    int ret = SFBUF_RingAddRead(hn, hn->trn[1].bufIn, len);

    if (ret != 0) {
        return ret;
    }
    return 0;
}

/* The splitter's extra work while a movie is getting ready: track counts, "ready" marks, the movie's details, switching
   off what the file lacks, and the jump record.
   Runs over and over while a movie gets ready (sfmps_ExecServerSub).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_ProcPrep
void sfmps_ProcPrep(SfdPly *hn) {
    int audio;
    int video;

    sfmps_GetStmNum(hn, &audio, &video);
    sfmps_ChkPrepFlg(hn);
    sfmps_SetMvInf(hn);
    sfmps_AdjustAvPlay(hn);
    sfmps_UpdateOther(hn);
}

/* Outbreak's SFPTS_WritePtsQue takes no `full` out-parameter; the header's prototype has one. */
int SFPTS_WritePtsQueNoFull(void *sfd, int index, SfdItem *item) __asm__("SFPTS_WritePtsQue");

/* Copies a packet's data into one of the splitter's output ring areas (filled from the start again once the end is
   reached), in two pieces when it goes round the end, and adds its time stamp (if it has one) to that area's list. Out:
   1 when copied; 0 when there was no room; an error otherwise.
   Runs while a movie plays, for each picture and sound packet (sfmps_CopyVideo, sfmps_CopyAudio).
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp, from another build, calls the same bytes
   sfmps_PutEs).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_PutEs (the same bytes as this function, under the donor's name)
int sfmps_CopyDstBuft(SfdPly *hn, int ch, unsigned char *data, int len, int pts) {
    SfdBufStat area;
    SfdItem e;
    int ret;
    char *addr0;
    char *addr1;
    int len0;
    int tail;

    ret = SFBUF_RingGetWrite(hn, ch, &area);
    if (ret != 0) {
        return ret;
    }
    len0 = area.ck0.len;
    addr0 = area.ck0.data;
    addr1 = area.ck1.data;
    tail = area.tailLen;
    if (len0 + area.ck1.len < len) {
        return 0;
    }
    if (len0 >= len) {
        MEM_Copy(addr0, (char *)data, len);
    } else {
        MEM_Copy(addr0, (char *)data, len0);
        MEM_Copy(addr1, (char *)data + len0, len - len0);
    }
    ret = SFBUF_RingAddWrite(hn, ch, len, tail);
    if (ret != 0) {
        return ret;
    }
    if (pts >= 0) {
        e.pos = pts;
        e.addr = addr0;
        e.size = len;
        ret = SFPTS_WritePtsQueNoFull(hn, ch, &e);
        if (ret != 0) {
            return ret;
        }
    }
    return 1;
}

extern int (*const sfmps_CopyPketFn[4])(SfdPly *hn, int stm, unsigned char *data, int len, int pts);

/* Delivers the data of the packet just read. It goes to a pipe (CRI's data holder, see libraries/README.md) registered
   for that track if there is one, otherwise to the function for its kind (pictures, sound, other data, filler). The
   pipes are kept by track number from 0xBC up. A packet header that cannot be read is reported (CRI's error 0xFF000D06)
   but the work goes on with what was read. In: `data`, `len`, what follows the packet's header; `used`, set to the
   bytes delivered; `result`, set to 1 when delivered. Out: 0, or an error.
   Runs while a movie plays, for each packet (sfmps_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp, from another build, calls the same bytes
   sfmps_PutPes).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_PutPes (the same bytes as this function, under the donor's name)
int sfmps_CopyPketData(SfdPly *hn, unsigned char *data, int len, int *used, int *result) {
    SfdMpsPrm *prm;
    MpsPesInf pes;
    int ret = 0;
    int size;
    int id;
    int kind;
    int no;
    int pts;
    SfdSj *obj;

    *used = 0;
    *result = 0;
    prm = hn->trn[1].hn.mps;
    if (MPS_GetPesInf(prm->mps, &pes) != 0) {
        ret = SFLIB_SetErr(hn, 0xFF000D06);
    }
    size = pes.dataSize;
    id = pes.streamId;
    kind = pes.streamKind;
    no = pes.streamNo;
    pts = pes.pts;
    if (size < 0) {
        return SFLIB_SetErr(hn, 0xFF000D0E);
    }
    if (size == 0) {
        *used = 0;
        *result = 1;
        return 0;
    }
    if (len < size) {
        return 0;
    }
    obj = prm->object[id - 0xBC];
    if (obj != 0) {
        *result = sfmps_PutAndNotify(obj, prm->stmCb, prm->stmCbObj, id, data, size);
    } else {
        *result = sfmps_CopyPketFn[kind](hn, no, data, size, pts);
    }
    if (*result != 0) {
        if (*result == 1) {
            *used = size;
        } else {
            ret = *result;
        }
    }
    return ret;
}

/* Takes apart the next unit of the file. In: `addr`, `len`, the data in hand; `used`, set to the bytes dealt with;
   `total`, all the data waiting. Out: 0, or an error.
   Runs over and over while a movie plays (sfmps_DecodeSomeUnit).
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp, from another build, calls the same bytes
   sfmps_DemuxChunk).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_DemuxChunk (the same bytes as this function, under the donor's name)
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int total) {
    SfdMpsPrm *prm;
    MpsHn *mps;
    int ret;
    int hdrLen;
    MpsScKind flags;
    int skip;
    int copied;
    int result;

    ret = 0;
    *used = 0;
    prm = hn->trn[1].hn.mps;
    mps = prm->mps;
    /* Step 1. Check that more can be taken now. */
    if (sfmps_ChkSupply(hn, addr, len, total) == 0) {
        return ret;
    }
    /* Step 2. Read the headers at this place; keep a copy of a file header for the jump record. */
    if (MPS_DecHd(mps, addr, len, &hdrLen, &flags) != 0) {
        ret = SFLIB_SetErr(hn, 0xFF000D03);
    }
    if (flags & MPS_SC_SYSHDR) {
        sfmps_SetMpsRaw(hn, mps, addr, len);
    }
    /* Step 3. By what was found: an end mark that is stepped over (4 bytes; with end-to-end play one more joined file
       is counted); nothing recognised, so skip to the next mark; a packet, whose data is delivered. */
    if (flags == MPS_SC_END && SFCON_IsEndcodeSkip(hn) != 0) {
        sfmps_Concat(hn);
        *used = 4;
    } else if (flags == MPS_SC_END && SFCON_IsSystemEndcodeSkip(hn) != 0) {
        *used = 4;
    } else if (flags == 0) {
        sfmps_SkipNext(hn, addr, len, &skip);
        *used = skip;
    } else if (!(flags & MPS_SC_PES)) {
        ret = SFLIB_SetErr(hn, 0xFF000D05);
    } else {
        ret = sfmps_CopyPketData(hn, addr + hdrLen, len - hdrLen, &copied, &result);
        if (result == 1) {
            *used = hdrLen + copied;
        }
    }
    return ret;
}
