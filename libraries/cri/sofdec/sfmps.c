// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps.c */
/* CRI Sofdec stream splitter (SFMPS): takes the movie's system stream apart into video, audio and user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"

extern int sfmps_short_writes;
void SFMPVP_Flush(SfdPly *hn, int endcode);
int sfmps_ExecServerSub(SfdPly *hn);
int sfmps_IsZero(unsigned char *p, int n);
int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos);
SfdBufInf *sfmps_GetSupSj(SfdPly *hn);
int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len);
int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len);
int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len);
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);
void sfmps_SetCustomPketLen(SfdPly *hn);

/* Shuts the splitter's file-format library (CRI's MPS, which reads the MPEG movie format) down; step 1 ("Finish") of
   stage 1's table. Out: 0.
   Runs when the game shuts the movie library down (SFTRN_Finish).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfd_mps_1_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Finish
int SFMPS_Finish(void) {
    MPS_Finish();
    return 0;
}

/* Gives the splitter (stage 1, which sorts a movie file into pictures, sound and other data) its turn of work; step 2
   of its table.
   Runs over and over while a movie plays, through stage 1's table of steps.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfd_mps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_ExecServer
int SFMPS_ExecServer(SfdPly *hn) {
    return sfmps_ExecServerSub(hn);
}

/* Works out how many bytes of movie data the splitter should step over to reach the next mark it understands. (A movie
   file is made of packs, blocks of a set size; each pack holds packets of picture, sound or other data. Each pack,
   packet and the file's end begin with a 4-byte mark: the bytes 0, 0, 1 and a kind.) A whole pack of zeros is skipped
   at once; else everything up to the first pack, packet or end mark. The last 1 to 3 bytes at the very end of the input
   area, too few to hold a mark, are skipped as well.
   Runs while a movie plays (sfmps_DecodeOneUnit), when the splitter meets data it does not understand.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_SkipNext
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip) {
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

/* Says whether `n` bytes are all zero (1) or not (0).
   Runs while a movie plays (sfmps_SkipNext).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_IsZero
int sfmps_IsZero(unsigned char *p, int n) {
    int i;

    for (i = 0; i < n; i++) {
        if (*p++ != 0) {
            return 0;
        }
    }
    return 1;
}

/* Says whether a place is the very end of the splitter's input area (1) or not (0). When the input pipe (CRI's data
   holder, see libraries/README.md) has no data block but does have a size or a start set, it is not the end.
   Runs while a movie plays (sfmps_SkipNext).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_IsEndOfRingBuf
int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos) {
    SfdBufInf *in = sfmps_GetSupSj(hn);

    if (in->data == 0 && (in->xsize != 0 || in->p0 != 0)) {
        return 0;
    }
    return pos == (unsigned char *)in->buf + in->size;
}

/* Writes data into a pipe (CRI's data holder, see libraries/README.md) and, when it all went in, calls a function to
   say so. Out: 1 when written, 0 when there was no room.
   No C code calls it; one function still in assembly in the game calls it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_PutAndNotify
int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len) {
    int ret = sfmps_CopySj(sj, data, len);

    if (ret == 1 && cb != 0) {
        cb(obj, arg);
    }
    return ret;
}

/* Chooses the picture track to play when the game has chosen none, by setting 59: at 2, track 2 when the file has two
   or more picture tracks; at any other value, or with fewer tracks, the default track the caller gives. Out: the track.
   Runs while a movie plays, as the splitter meets picture data (sfmps_CopyVideo).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_AutoVchPlay
int sfmps_AutoVchPlay(SfdPly *hn, int dflt) {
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

/* Takes in a packet of "other data". If it holds the movie's own header, the header is read, the packet length the
   header gives is noted (sfmps_SetCustomPketLen), and the header is passed to the extra output with the 18 bytes before
   it, the packet's own heading. Anything else goes to the extra output as it is. Out: 1 when dealt with, 0 when the
   output had no room.
   Runs while a movie plays, as the splitter meets "other data" (through the splitter's table of packet kinds).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_CopyPrvate
int sfmps_CopyPrvate(SfdPly *hn, int id, unsigned char *data, int len) {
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

/* Writes data into a pipe (CRI's data holder, see libraries/README.md), in up to two pieces (the second when the first
   runs to the end of the pipe's memory), but only when the pipe has room for all of it. A second piece that does not
   all fit is counted in sfmps_short_writes. Out: 1 when written, 0 when not.
   Runs while a movie plays (sfmps_PutUoch, sfmps_PutAndNotify).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_CopySj
int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len) {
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

/* Writes one piece of data into a pipe. Out: how many bytes fitted.
   Runs while a movie plays (sfmps_CopySj).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_ExecCopySj
int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len) {
    SfdSjChunk ck;

    sj->vtbl->getChunk(sj, 0, len, &ck);
    MEM_Copy(ck.data, (char *)data, ck.len);
    sj->vtbl->putChunk(sj, 1, &ck);
    return ck.len;
}

/* Takes in a packet of filler: it is thrown away. Out: 1.
   Runs while a movie plays, as the splitter meets filler (through the splitter's table of packet kinds).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_CopyPadding
int sfmps_CopyPadding(void) {
    return 1;
}

/* Says whether a mark really ends the movie: an end mark does, unless end-to-end play or a setting says to step over
   it. Out: 1 or 0.
   Runs while a movie plays (sfmps_ChkSupply).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_IsEffectiveEndcode
int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind) {
    if (kind != MPS_SC_END) {
        return 0;
    }
    if (SFCON_IsEndcodeSkip(hn) || SFCON_IsSystemEndcodeSkip(hn)) {
        return 0;
    }
    return 1;
}

/* Marks the splitter's three output areas (sound, pictures, extra data) as having (or not having) their last data, and
   tells the picture decoder to finish what it holds.
   Runs once as the movie's data ends (sfmps_ChkSupply).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
void sfmps_SetTermDst(SfdPly *hn, int value, int endcode) {
    SfdTrnSlot *mps = &hn->trn[1];

    SFBUF_SetTermFlg(hn, mps->bufOut[1], value);
    SFBUF_SetTermFlg(hn, mps->bufOut[0], value);
    SFBUF_SetTermFlg(hn, mps->bufOut[2], value);
    SFMPVP_Flush(hn, endcode);
}

/* Decides whether the splitter can take in more data now. It answers 0 when the movie has ended (an end mark that
   counts, or the supply has run dry), and also while less than a whole pack is in hand at a pack's start. On meeting an
   end mark it also notes the total read so far (+4 bytes, the end mark itself), once. In: the data in the first piece;
   `total`, all the data waiting. Out: 1 to go on, 0 to wait or stop.
   Runs while a movie plays (sfmps_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/0034f4c0.c sfmps_ChkSupply
int sfmps_ChkSupply(SfdPly *hn, unsigned char *addr, int len, int total) {
    SfdTrnSlot *slot = &hn->trn[1];
    SfdMpsPrm *prm = slot->hn.mps;
    int ring = slot->bufIn;
    int unit = hn->cre.unit;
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
        sfmps_SetTermDst(hn, 1, 1);
        return 0;
    }
    if (total < 4 && SFBUF_GetTermFlg(hn, ring) == 1) {
        sfmps_SetTermDst(hn, 1, prm->endcode);
        return 0;
    }
    if (len < unit) {
        return code != MPS_SC_PACK;
    }
    return 1;
}
