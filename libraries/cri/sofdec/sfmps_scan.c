// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan.c */
/* CRI Sofdec stream splitter: its buffers' flags, the system headers it has seen and the user data output.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"

/* Outbreak's symbols for DW4's two system-header getters: its MPS_GetSysHd is DW4's MPS_GetSysHdOfKind, and its
   MPS_GetLastSysHd is DW4's MPS_GetSysHd */
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");
int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out) __asm__("MPS_GetLastSysHd");

enum {
    SFMPS_OUT_VIDEO = 0,
    SFMPS_OUT_AUDIO = 1,
    SFMPS_OUT_USER = 2,
    SFMPS_NO_CH = 8
};

SfdBufInf *sfmps_GetSupSj(SfdPly *hn);
int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len);
int sfmps_GetPrepDst(SfdPly *hn);
void sfmps_SetPrepDst(SfdPly *hn, int value);
int sfmps_IsPrepEnd(SfdPly *hn, int ch);
int sfmps_DestroySub(MpsHn *mps);
SfdRecSys *sfmps_GetHd(SfdPly *hn);

/* Gives the next data waiting in the splitter's input area. The area is a ring (filled from the start again once its
   end is reached), so the data can be in two pieces: it gives the first piece's address and length, and the total of
   both pieces. `limit` is taken in but not used.
   Runs while a movie plays (sfmps_DecodeSomeUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_RingGetRead
int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total) {
    SfdBufStat stat;
    int ret;

    ret = SFBUF_RingGetRead(hn, hn->trn[1].bufIn, &stat);
    if (ret == 0) {
        *len = stat.ck0.len;
        *addr = (unsigned char *)stat.ck0.data;
        *total = stat.ck0.len + stat.ck1.len;
    }
    return ret;
}

/* Hands a packet of other data to the extra output for its track ("Uoch": CRI's short name for a user output channel),
   and calls the two functions registered for that output when the data went in. Out: 1 when dealt with (also when
   nothing is listening), 0 when there was no room.
   Runs while a movie plays, as the splitter meets "other data" (sfmps_CopyPrvate).
   Name: CRI's, from Digimon World 4's decomp (Monster Hunter's symbol list, from another build of the library, names
   the function at the same place sfmps_CopyUsrSj).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_PutUoch
int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len) {
    SfdUoch uoch;
    int ret;
    void (*begin)(void *hn, int id);
    void (*end)(void *arg, int id);
    void *arg;

    if (hn->trn[1].bufOut[SFMPS_OUT_USER] == SFMPS_NO_CH) {
        return 1;
    }
    SFBUF_GetUoch(hn, hn->trn[1].bufOut[SFMPS_OUT_USER], id, &uoch);
    begin = uoch.begin;
    end = uoch.end;
    arg = uoch.arg;
    if (uoch.sj == 0) {
        return 1;
    }
    ret = sfmps_CopySj(uoch.sj, data, len);
    if (ret == 1) {
        if (begin != 0) {
            begin(hn, id);
        }
        if (end != 0) {
            end(arg, id);
        }
    }
    return ret;
}

/* Says whether all three of the splitter's output areas (sound, pictures, extra data) are marked as having their last
   data (1) or not (0).
   Runs while a movie plays (sfmps_ExecServerSub).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_GetTermDst
int sfmps_GetTermDst(SfdPly *hn) {
    SfdTrnSlot *mps = &hn->trn[1];
    int a;
    int b;
    int c;

    a = SFBUF_GetTermFlg(hn, mps->bufOut[1]);
    b = SFBUF_GetTermFlg(hn, mps->bufOut[0]);
    c = SFBUF_GetTermFlg(hn, mps->bufOut[2]);
    return a & b & c;
}

/* Marks the splitter's output areas as ready once its input area is marked ready and enough of the file has come in.
   Runs while a movie gets ready (sfmps_ProcPrep).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_ChkPrepFlg
void sfmps_ChkPrepFlg(SfdPly *hn) {
    int in;

    if (sfmps_GetPrepDst(hn) != 1) {
        in = hn->trn[1].bufIn;
        if (SFBUF_GetPrepFlg(hn, in) == 1 && sfmps_IsPrepEnd(hn, in) != 0) {
            sfmps_SetPrepDst(hn, 1);
        }
    }
}

/* Says whether any of the splitter's three output areas is marked as ready (1) or not (0).
   Runs while a movie gets ready (sfmps_ChkPrepFlg).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_GetPrepDst
int sfmps_GetPrepDst(SfdPly *hn) {
    SfdTrnSlot *mps = &hn->trn[1];
    int a;
    int b;
    int c;

    a = SFBUF_GetPrepFlg(hn, mps->bufOut[1]);
    b = SFBUF_GetPrepFlg(hn, mps->bufOut[0]);
    c = SFBUF_GetPrepFlg(hn, mps->bufOut[2]);
    return a | b | c;
}

/* Sets the "ready" mark of the splitter's three output areas.
   Runs while a movie gets ready (sfmps_ChkPrepFlg).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_SetPrepDst
void sfmps_SetPrepDst(SfdPly *hn, int value) {
    SfdTrnSlot *mps = &hn->trn[1];

    SFBUF_SetPrepFlg(hn, mps->bufOut[1], value);
    SFBUF_SetPrepFlg(hn, mps->bufOut[0], value);
    SFBUF_SetPrepFlg(hn, mps->bufOut[2], value);
}

/* Gives the largest numbers of sound tracks and picture tracks that the file's own headers have announced so far,
   looking through the 3 kinds of header the format library keeps.
   Runs while a movie gets ready, and as the splitter meets picture data (sfmps_ProcPrep, sfmps_AutoVchPlay).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_GetStmNum
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video) {
    MpsSysHd hd;
    int i = 0;
    int maxAudio = 0;
    int maxVideo = 0;
    SfdMpsPrm *prm = hn->trn[1].hn.mps;
    MpsHn *mps = prm->mps;

    do {
        MPS_GetSysHdOfKind(mps, &hd, i++);
        if (hd.audioBound >= maxAudio) {
            maxAudio = hd.audioBound;
        }
        if (hd.videoBound >= maxVideo) {
            maxVideo = hd.videoBound;
        }
    } while (i < 3);
    prm->videoBound = maxVideo;
    prm->audioBound = maxAudio;
    *audio = maxAudio;
    *video = prm->videoBound;
}

/* Keeps a copy of one of the file's own headers, as it came (up to 176 bytes), in the jump record: one that announces
   pictures in the first place, one that announces sound in the second. They are needed again after a jump. Once the
   record's part is marked finished (valid), or with no jump record, it does nothing.
   Runs while a movie plays, as the splitter meets a header (sfmps_DecodeOneUnit); it does nothing in either game, which
   give no jump record.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_SetMpsRaw
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len) {
    SfdRecSys *rec;
    SfdSysHd *raw;
    char *dst;
    MpsSysHd sys;
    int n;

    rec = sfmps_GetHd(hn);
    if (rec == 0 || rec->valid != 0) {
        return;
    }
    MPS_GetSysHd(mps, &sys);
    n = len > 176 ? 176 : len;
    raw = &rec->syshd;
    if (sys.videoBound > 0) {
        raw->len[0] = n;
        dst = raw->data[0];
    } else if (sys.audioBound > 0) {
        raw->len[1] = n;
        dst = raw->data[1];
    } else {
        return;
    }
    MEM_Copy(dst, (char *)data, n);
}

/* Frees the splitter's file-format reader; a failure is reported as CRI's error 0xFF000D0A. Step 4 ("Destroy") of stage
   1's table.
   Runs when a movie player is freed (sfply_TrDestroy).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Destroy
void SFMPS_Destroy(SfdPly *hn) {
    if (sfmps_DestroySub(hn->trn[1].hn.mps->mps) != 0) {
        SFLIB_SetErr(hn, 0xFF000D0A);
    }
}

/* Reads again, after a jump, the two file headers kept in the jump record. Out: 0, or CRI's error 0xFF000D0D when
   either cannot be read.
   Runs from SFMPS_Seek, which nothing in either game reaches.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_ReprocessHdr
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec) {
    int consumed;
    MpsScKind flags;
    SfdSysHd *raw = &rec->syshd;
    MpsHn *mps = prm->mps;
    int r0 = MPS_DecHd(mps, (unsigned char *)raw->data[0], raw->len[0], &consumed, &flags);
    int r1 = MPS_DecHd(mps, (unsigned char *)raw->data[1], raw->len[1], &consumed, &flags);

    if (r0 != 0 || r1 != 0) {
        return SFLIB_SetErr(hn, 0xFF000D0D);
    }
    return r1;
}

/* Says whether enough of the file, in bytes, has come in for the movie to start. The amount: the input area's size
   given when the player was made; if none, the input pipe's own size; if none, setting 22 (bytes to read first). The
   smaller of that and setting 22 is the amount needed. Out: 1 when enough, else 0.
   Runs while a movie gets ready (sfmps_ChkPrepFlg).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_IsPrepEnd
int sfmps_IsPrepEnd(SfdPly *hn, int ch) {
    int *cond = hn->cond;
    SfdBufInf *in = sfmps_GetSupSj(hn);
    int size = hn->cre.bufSize[0];
    int need = cond[22];            /* setting 22: the bytes to read before starting */
    int prep;

    if (size <= 0) {
        size = in->size;
    }
    if (size <= 0) {
        size = need;
    }
    prep = (size < need) ? size : need;
    if (SFBUF_GetWTot(hn, 0) >= prep) {
        return 1;
    }
    return 0;
}

/* Counts one more file joined on in end-to-end play (the count SFMPS_GetConcatCnt reads).
   Runs while a movie plays, as the splitter steps over an end mark to the next joined file (sfmps_DecodeOneUnit).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
void sfmps_Concat(void *sfd) {
    SfdPly *hn = sfd;

    hn->trn[1].hn.mps->concatCnt++;
}
