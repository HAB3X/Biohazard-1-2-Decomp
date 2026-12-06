// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define sfmps_Demux sfmps_DecodeSomeUnit
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

extern enum {
    SFD_STAT_PLAYING = 2
};

int sfmps_ExecServerSub(SfdPly *hn);

int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *avail);
// src: DW4 src/cri/sfmps.c sfmps_DemuxChunk
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int avail);
int sfmps_Demux(SfdPly *hn);

int sfmps_RingAddRead(SfdPly *hn, int len);

int sfmps_GetTermDst(SfdPly *hn);

void sfmps_ProcPrep(SfdPly *hn);

void sfmps_ChkPrepFlg(SfdPly *hn);

void sfmps_AdjustAvPlay(SfdPly *hn);

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);

void sfmps_SetMvInf(SfdPly *hn);

void sfmps_UpdateOther(SfdPly *hn);

/* Demultiplexes the program stream a unit at a time until the input runs dry or a unit fails. */
// src: DW4 src/cri/sfmps.c sfmps_Demux
int sfmps_Demux(SfdPly *hn) {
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

// src: DW4 src/cri/sfmps.c sfmps_ExecServerSub
int sfmps_ExecServerSub(SfdPly *hn)  {
    int ret;

    if (sfmps_GetTermDst(hn) == 1) {
        return 0;
    }
    ret = sfmps_Demux(hn); /* Outbreak's sets no system header callback here */
    if (hn->stat == SFD_STAT_PLAYING) {
        sfmps_ProcPrep(hn);
    }
    return ret;
}

int sfmps_Demux(SfdPly *hn);

/* matching construct: hand search — declared int with no return statement, and the call wrapped in a
 * do-while(0) block, which keeps it from being a tail call */
// src: DW4 src/cri/sfmps.c sfmps_RingAddRead
int sfmps_RingAddRead(SfdPly *hn, int len)  {
    do {
        SFBUF_RingAddRead(hn, hn->trn[1].bufIn, len);
    } while (0);
}

int sfmps_GetTermDst(SfdPly *hn);

// src: DW4 src/cri/sfmps.c sfmps_ProcPrep
void sfmps_ProcPrep(SfdPly *hn)  {
    int audio;
    int video;

    sfmps_GetStmNum(hn, &audio, &video);
    sfmps_ChkPrepFlg(hn);
    sfmps_SetMvInf(hn);
    sfmps_AdjustAvPlay(hn); /* Outbreak's keeps no picture record */
    sfmps_UpdateOther(hn);
}

void sfmps_ChkPrepFlg(SfdPly *hn);

void sfmps_AdjustAvPlay(SfdPly *hn);

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);

void sfmps_SetMvInf(SfdPly *hn);

void sfmps_UpdateOther(SfdPly *hn);

/* Outbreak's SFPTS_WritePtsQue takes no `full` out-parameter; the header's prototype has one. */
int SFPTS_WritePtsQueNoFull(void *sfd, int index, SfdItem *item) __asm__("SFPTS_WritePtsQue");

/* Copies len bytes of elementary stream into the output ring buffer of channel ch (in two pieces when it wraps),
   queueing the time stamp when there is one. Zero when the ring has no room. */
// src: DW4 src/cri/sfmps.c sfmps_PutEs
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

/* The fields of the last PES packet header that Outbreak's MPS_GetPketHd fills. */
typedef struct SfmpsPesInf {
    int id;           /* 0: the stream id */
    int kind;         /* 4: MPS_PES_* */
    int no;           /* 8: the stream's number within its kind */
    int unk0C;
    int unk10;
    int pts;          /* 20 */
    int unk18;
    int size;         /* 28: the packet's bytes after the header */
} SfmpsPesInf;

int MPS_GetPketHd(void *mps, SfmpsPesInf *out);
int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);
extern int (*const sfmps_CopyPketFn[4])(SfdPly *hn, int stm, unsigned char *data, int len, int pts);

/* Hands the packet data at `data` to the stream object registered for its id or, failing that, to the copy
   function of its kind. *used is the size taken (set only when it all went in) and *result the handler's answer. */
// src: DW4 src/cri/sfmps.c sfmps_PutPes
int sfmps_CopyPketData(SfdPly *hn, unsigned char *data, int len, int *used, int *result) {
    SfdMpsPrm *prm;
    SfmpsPesInf pes;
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
    if (MPS_GetPketHd(prm->mps, &pes) != 0) {
        ret = sfd_ReportError(hn, 0xFF000D06);
    }
    size = pes.size;
    id = pes.id;
    kind = pes.kind;
    no = pes.no;
    pts = pes.pts;
    if (size < 0) {
        return sfd_ReportError(hn, 0xFF000D0E);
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

int sfmps_ChkSupply(SfdPly *hn, unsigned char *addr, int len, int total);
int MPS_DecodeChunk(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len);
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);
void Sofdec_increment_program_context_word14_candidate(void *hn);

/* Decodes the unit at addr: the headers by MPS_DecodeChunk, then by what they were: an end code, padding to skip,
   or a packet to copy. *used is the number of bytes to take off the input. */
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int total) {
    SfdMpsPrm *prm;
    MpsHn *mps;
    int ret;
    int hdrLen;
    int flags;
    int skip;
    int copied;
    int result;

    ret = 0;
    *used = 0;
    prm = hn->trn[1].hn.mps;
    mps = prm->mps;
    if (sfmps_ChkSupply(hn, addr, len, total) == 0) {
        return ret;
    }
    if (MPS_DecodeChunk(mps, addr, len, &hdrLen, &flags) != 0) {
        ret = sfd_ReportError(hn, 0xFF000D03);
    }
    if (flags & MPS_SC_SYSHDR) {
        sfmps_SetMpsRaw(hn, mps, addr, len);
    }
    if (flags == MPS_SC_END && SFCON_IsEndcodeSkip(hn) != 0) {
        Sofdec_increment_program_context_word14_candidate(hn);
        *used = 4;
    } else if (flags == MPS_SC_END && SFCON_IsSystemEndcodeSkip(hn) != 0) {
        *used = 4;
    } else if (flags == 0) {
        sfmps_SkipNext(hn, addr, len, &skip);
        *used = skip;
    } else if (!(flags & MPS_SC_PES)) {
        ret = sfd_ReportError(hn, 0xFF000D05);
    } else {
        ret = sfmps_CopyPketData(hn, addr + hdrLen, len - hdrLen, &copied, &result);
        if (result == 1) {
            *used = hdrLen + copied;
        }
    }
    return ret;
}
