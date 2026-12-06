// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

extern int sfmps_short_writes;

int sfmps_ExecServerSub(SfdPly *hn);

int sfmps_IsZero(unsigned char *p, int n);

int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos);

SfdBufInf *sfmps_GetSupSj(SfdPly *hn);

int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len);

int sfmps_AutoVchPlay(SfdPly *hn, int dflt);

int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len);

int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len);

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);

void sfmps_SetCustomPketLen(SfdPly *hn);

int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind);

void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);

int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);

int SFD_SetStmObject(SfdPly *hn, int id, void *object, int (*cb)(void *obj, int arg), void *cbObj);

// src: DW4 src/cri/sfmps.c SFMPS_Finish
int SFMPS_Finish(void)  {
    MPS_Finish();
    return 0;
}

// src: DW4 src/cri/sfmps.c SFMPS_ExecServer
int SFMPS_ExecServer(SfdPly *hn)  {
    return sfmps_ExecServerSub(hn);
}

int sfmps_ExecServerSub(SfdPly *hn);

/* How many bytes to skip before the next start code: the zero padding, or up to the first start code. */
// src: DW4 src/cri/sfmps.c sfmps_SkipNext
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip)  {
    int n;
    int count;

    *skip = 0;
    n = hn->cre.unit;
    if (size >= n + 3 && sfmps_IsZero(buf, n) != 0) {
        *skip = n;
        return;
    }
    count = 0;
    while (size >= 4) {
        if (MPS_GetStartCodeKind(buf++) & (MPS_SC_END | MPS_SC_PES | MPS_SC_PACK)) {
            *skip = count;
            return;
        }
        size--;
        count++;
    }
    if (size >= 1 && size <= 3 && sfmps_IsEndOfRingBuf(hn, buf + size) != 0) {
        count += size;
    }
    *skip = count;
}

// src: DW4 src/cri/sfmps.c sfmps_IsZero
int sfmps_IsZero(unsigned char *p, int n)  {
    int i;

    for (i = 0; i < n; i++) {
        if (*p++ != 0) {
            return 0;
        }
    }
    return 1;
}

/* Whether pos is the end of the input channel's buffer, once the channel has stopped filling. */
// src: DW4 src/cri/sfmps.c sfmps_IsEndOfRingBuf
int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos)  {
    SfdBufInf *in = sfmps_GetSupSj(hn);

    if (in->data == 0 && (in->xsize != 0 || in->p0 != 0)) {
        return 0;
    }
    return pos == (unsigned char *)in->buf + in->size;
}

SfdBufInf *sfmps_GetSupSj(SfdPly *hn);

/* Puts data into a ring and, when it went in, runs the callback. */
// src: DW4 src/cri/sfmps.c sfmps_PutAndNotify
int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len)  {
    int ret = sfmps_CopySj(sj, data, len);

    if (ret == 1 && cb != 0) {
        cb(obj, arg);
    }
    return ret;
}

/* Whether a packet split across a pack may be passed on as it is. */
// src: DW4 src/cri/sfmps.c sfmps_AutoVchPlay
int sfmps_AutoVchPlay(SfdPly *hn, int dflt)  {
    int mode = SFSET_GetCond(hn, SFD_COND_DEMUX_SPLIT);
    int audio;
    int video;

    if (mode == 1) {
        return dflt;
    }
    if (mode < 2) {
        return dflt;
    }
    if (mode == 2) {
        sfmps_GetStmNum(hn, &audio, &video);
        return video >= 2 ? mode : dflt;
    }
    return dflt;
}

/* The packet handler for private stream 2: a CRI header is taken in, the rest is user data. */
// src: DW4 src/cri/sfmps.c sfmps_CopyPrvate
int sfmps_CopyPrvate(SfdPly *hn, int id, unsigned char *data, int len)  {
    int found;

    if (SFHDS_SetHdr(hn, id, data, len, &found) != 0) {
        sfmps_SetCustomPketLen(hn);
        if (found != 0) {
            sfmps_PutUoch(hn, 0, data - 18, len + 18);
        }
        return 1;
    }
    return sfmps_PutUoch(hn, id, data, len);
}

int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len);

/* Writes data into a ring in up to two pieces when it has room for all of it. */
// src: DW4 src/cri/sfmps.c sfmps_CopySj
int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len)  {
    int n;

    if (sj->vtbl->getNumData(sj, 0) < len) {
        return 0;
    }
    n = sfmps_ExecCopySj(sj, data, len);
    if (n == 0) {
        return 0;
    }
    len -= n;
    data += n;
    if (len > 0 && sfmps_ExecCopySj(sj, data, len) != len) {
        sfmps_short_writes++;
    }
    return 1;
}

// src: DW4 src/cri/sfmps.c sfmps_ExecCopySj
int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len)  {
    SfdSjChunk ck;

    sj->vtbl->getChunk(sj, 0, len, &ck);
    MEM_Copy(ck.data, (char *)data, ck.len);
    sj->vtbl->putChunk(sj, 1, &ck);
    return ck.len;
}

// src: DW4 src/cri/sfmps.c sfmps_CopyPadding
int sfmps_CopyPadding(void)  {
    return 1;
}

/* An end code ends the stream unless the next stream is linked or the supply is still open. */
// src: DW4 src/cri/sfmps.c sfmps_IsEffectiveEndcode
int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind)  {
    if (kind != MPS_SC_END) {
        return 0;
    }
    if (SFCON_IsEndcodeSkip(hn) || SFCON_IsSystemEndcodeSkip(hn)) {
        return 0;
    }
    return 1;
}

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);

void sfmps_SetCustomPketLen(SfdPly *hn);

void sfmps_SetTermDst(char *sfd, int flg, int a) {
    int *term = (int *)(sfd + 0x1AE4);

    SFBUF_SetTermFlg(sfd, term[6], flg);
    SFBUF_SetTermFlg(sfd, term[5], flg);
    SFBUF_SetTermFlg(sfd, term[7], flg);
    SFMPVP_Flush(sfd, a);
}

/* The parts of the handle that sfmps_ChkSupply reads, in Outbreak's layout (this file's SfdPly is DW4's). */
typedef struct SfmpsPrmView {
    char pad0[0x30];
    int endcode;            /* 0x30: the last start code seen was an end code */
} SfmpsPrmView;

typedef struct SfmpsSlotView {
    char pad0[8];
    SfmpsPrmView *prm;      /* 0x8: the module's work */
    char padC[4];
    int bufIn;              /* 0x10 */
    char pad14[12];
    int readTot;            /* 0x20: the bytes read from the input; -1 when unknown */
} SfmpsSlotView;

typedef struct SfmpsPlyView {
    char pad0[0x28];
    int unit;               /* 0x28: the input's sector size */
    char pad2C[0x1AE4 - 0x2C];
    SfmpsSlotView slot;     /* 0x1AE4: the second stream slot, the system module's */
} SfmpsPlyView;

/* Whether the demuxer may take more input now: 0 when an end code or the end of the supply ended the stream,
   1 when a full sector is there or no pack header starts it. */
// src: GODHAND src/cod/0034f4c0.c sfmps_ChkSupply
int sfmps_ChkSupply(SfdPly *hn, unsigned char *addr, int len, int total) {
    SfmpsPlyView *view = (SfmpsPlyView *)hn;
    SfmpsSlotView *slot = &view->slot;
    SfmpsPrmView *prm = slot->prm;
    int ring = slot->bufIn;
    int unit = view->unit;
    int code;

    if (len >= 4) {
        code = MPS_GetStartCodeKind(addr);
        if (code == MPS_SC_END) {
            if (slot->readTot < 0) {
                slot->readTot = SFBUF_GetRTot(hn, ring) + 4;
            }
            prm->endcode = 1;
        } else if (code != 0) {
            prm->endcode = 0;
        }
    } else {
        code = 0;
    }
    if (sfmps_IsEffectiveEndcode(hn, code) != 0) {
        sfmps_SetTermDst((char *)hn, 1, 1);
        return 0;
    }
    if (total < 4 && SFBUF_GetTermFlg(hn, ring) == 1) {
        sfmps_SetTermDst((char *)hn, 1, prm->endcode);
        return 0;
    }
    if (len < unit) {
        return code != MPS_SC_PACK;
    }
    return 1;
}
