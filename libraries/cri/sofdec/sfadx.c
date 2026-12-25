// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfadx.c */
/* The sound part of a Sofdec movie (the title screen's and the cut-scene films): checking ADX headers, the memory areas
   for a movie's sound, the ADX sound player (ADXT) that plays it, the movie clock taken from the sound, and its
   left-right position (pan) and volume. A movie player keeps its sound part in slot 3 of its list of parts (h->trn[3]).
   The movie library reaches most of these through sfadx_handler, its table of sound steps (cri_sdk_tables_f1/f2.c).
   Error 0xFF000C03 is CRI's "this part does not take that call".
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/string_2.h"
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/uty.h"
#include "cri/cri_adxt.h"
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern int sfadxt_stat;
extern SfdAdxCfg sfadxt_para;
extern AdxtObj *sfadxt_save_hn;
extern char D_00222278[];

int sfadxt_ExecServerSub(SfdPly *h);
AdxtObj *sfadxt_RestoreAdxtHn(void);
int sfadxt_GetTime(void *sfd, int *time, int *unit);
void sfadxt_WaitStart(SfdPly *h, int value);
SfdRecAudio *sfadxt_GetHd(SfdPly *h);

/* Says whether data starts with the 288-byte ADX header that movie sound tracks use: the ADX mark at the front and
   the text "(c)CRI" at the end. The header's size is passed back. Out: 1 when it does.
   sfcre_AnalyAdxAlign4 calls it when a movie file is opened, to find the sound track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_IsHeader
int SFADXT_IsHeader(unsigned char *header, int length, int *headerSize) {
    *headerSize = 288;
    if (length < 288) {
        return 0;
    }
    if (header[0] != 0x80) {
        return 0;
    }
    if (header[1] != 0) {
        return 0;
    }
    return strncmp(header + 282, D_00222278 /* "(c)CRI" */, 6) == 0;
}

/* Says whether data starts with the 18-byte block that ends an ADX sound track. The block's size is passed back.
   Out: 1 when it does.
   Nothing in the game calls it; it comes with the library.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_IsEndcode
int SFADXT_IsEndcode(unsigned char *header, int length, int *headerSize) {
    *headerSize = 18;
    if (length < 18) {
        return 0;
    }
    if (header[0] != 0x80) {
        return 0;
    }
    return header[1] == 1;
}

/* Sets the memory areas the next movie's sound will use, each moved up to a 32-byte boundary.
   mwsfcre_CreateSfd calls it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFD_SetAdxtPara
void SFD_SetAdxtPara(SfdAdxCfg *cfg) {
    sfadxt_para.bsize = cfg->bsize;
    sfadxt_para.buf = (char *)(((int)cfg->buf + 31) & ~31);
    sfadxt_para.xsize = cfg->xsize;
    sfadxt_para.maxnch = cfg->maxnch;
    sfadxt_para.work = (char *)(((int)cfg->work + 31) & ~31);
    sfadxt_para.rsv = cfg->rsv;
    sfadxt_para.worksize = cfg->worksize;
}

/* Starts the movie decoder's sound part: the sound library underneath, and no areas set yet. Out: 0.
   The movie library calls it through its table of sound steps (sfadx_handler) when the library starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Init
int SFADXT_Init(void) {
    ADXT_Init();
    SFA_Init();
    UTY_MemsetDword(&sfadxt_para, 0, sizeof(SfdAdxCfg) / 4);
    return 0;
}

/* Shuts the movie decoder's sound part down. Out: 0.
   Reached through sfadx_handler when the movie library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Finish
int SFADXT_Finish(void) {
    SFA_Finish();
    ADXT_Finish();
    return 0;
}

/* Does one round of work for a movie's sound: feeds it data and checks whether it has ended (sfadxt_ExecServerSub).
   Reached through sfadx_handler while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_ExecServer
void SFADXT_ExecServer(SfdPly *h) {
    sfadxt_ExecServerSub(h);
}

/* Takes up to `n` bytes of free room from a pipe (a CRI stream joint: a queue of bytes between two parts).
   sfadxt_CopyData calls it while it feeds sound from the movie file to the sound player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetFreeChunk
void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck) {
    sj->vtbl->getChunk(sj, 0, n, ck);
}

/* Passes the `len` bytes written into a stretch of room on down the pipe as data, and hands the unused rest back.
   sfadxt_CopyData calls it after each copy of sound data.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_PutDataChunk
void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck) {
    SfdSjChunk rest;
    if (len == 0) {
        sj->vtbl->ungetChunk(sj, 0, ck);
        return;
    }
    SJ_SplitChunk(ck, len, ck, &rest);
    sj->vtbl->putChunk(sj, 1, ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
}

/* Counts how many bytes of whole 18-byte ADX blocks lie in a stretch of data before its end, or before the block
   that ends the sound track. `found` says whether that end block was met.
   sfadxt_AdjustSync calls it when it drops sound to line the sound up with the pictures.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_AdjDiscard
int sfadxt_AdjDiscard(char *records, int length, int *found) {
    int ftrlen;
    int pos;
    *found = 0;
    for (pos = 0; pos < length; pos += 18) {
        if (ADXT_IsEndcode(records, 18, &ftrlen) != 0) {
            *found = 1;
            break;
        }
        records += 18;
    }
    return pos;
}

/* Finds where the 18-byte ADX blocks begin in sound data that arrives without a header. Every block starts with two
   bytes whose top bit is clear, except the end block. Each even starting point in the first 36 bytes is tried: the
   right one has no block starting with a set top bit. If every start fails, the one that reaches a real end block is
   taken; if none does, error 0xFF000C0A (no sound blocks found) is reported.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. best is declared after found; in the plain order 8 instructions use other registers.
   sfadxt_ExcludeHdr calls it when a movie's sound starts without its header.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_SearchAlign
char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size) {
    int ftrlen;
    char *end = buf + size;
    char *base;
    char *p;
    char *bestBase = 0;
    int found = 0;
    char *best = 0;
    for (base = buf; base < buf + 36; base += 2) {
        found = 0;
        for (p = base; p < end; p += 18) {
            if (*p < 0) {
                found = 1;
                if (ADXT_IsEndcode(p, 18, &ftrlen) != 0 && best < p) {
                    best = p;
                    bestBase = base;
                }
                break;
            }
        }
        if (!found) {
            break;
        }
    }
    if (found) {
        if (bestBase == 0) {
            SFLIB_SetErr(h, 0xFF000C0A);
            return buf;
        }
        base = bestBase;
    }
    return base;
}

/* Gives a movie sound track's number of channels and sampling rate, from the details read from the file. Out: 0, or
   -1 when they are not known yet.
   sfadxt_AdjustSync and sfadxt_ExcludeSilence call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetNchSfreq
int sfadxt_GetNchSfreq(SfdPly *h, int *nch, int *sfreq) {
    SfdRecAudio *info = sfadxt_GetHd(h);
    if (info == 0) {
        return -1;
    }
    *nch = info->nch;
    *sfreq = info->sfreq;
    return 0;
}

/* Says whether the sound player has finished reading the sound track's header.
   SFADXT_Pause and sfadxt_SetAdxtHd call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_IsEndDecinfo
int sfadxt_IsEndDecinfo(AdxtObj *adxt) {
    if ((unsigned int)ADXT_GetStat(adxt) < 2) {
        return 0;
    }
    return 1;
}

/* Makes the sound player for a movie's sound track, or, when the decoder is only being reset, takes back the one
   kept from before. The sound player's own error recovery is switched off; the movie decoder handles errors.
   SFADXT_Create calls it when a movie with sound starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_CreateEx
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg) {
    AdxtObj *adxt;
    AdxtObj *ret;
    if (SFPLY_GetResetFlg() != 1) {
        adxt = ADXT_Create(cfg->maxnch, cfg->work, cfg->worksize);
    } else {
        adxt = sfadxt_RestoreAdxtHn();
    }
    ret = 0;
    if (adxt != 0) {
        ADXT_SetAutoRcvr(adxt, 0);
        ret = adxt;
    }
    return ret;
}

/* Gives the sound player that was kept over a reset.
   sfadxt_CreateEx calls it when the movie player is being reset.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_RestoreAdxtHn
AdxtObj *sfadxt_RestoreAdxtHn(void) {
    return sfadxt_save_hn;
}

/* Makes the sound the movie's clock: pictures are then shown by how far the sound has played.
   SFADXT_Create calls it when a movie with sound starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_SetTimeFn
void sfadxt_SetTimeFn(SfdPly *h) {
    SFTIM_SetTimeFn(h, sfadxt_GetTime, 2);
    SFSET_SetCond(h, SFD_COND_SYNCMODE, 2);
}

/* Gives how far a movie's sound has played, smoothed with the processor's own timer so the clock moves evenly
   between the sound player's updates.
   sfadxt_GetTime calls it each time the movie player reads its clock.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTimeTst
void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1) {
    SfdRatio master;
    SfdRatio timer;
    SfdRatio result;
    int time;
    int unit;
    sfadxt_stat = ADXT_GetStat(adxt);
    ADXT_GetTime(adxt, &time, &unit);
    master.num = time;
    master.den = unit;
    timer.num = UTY_GetTmr();
    timer.den = UTY_GetTmrUnit();
    SFTST_Calc(blk, &master, &timer, &result);
    *out0 = result.num;
    *out1 = result.den;
}

/* Frees a movie's sound player. Out: 0.
   SFADXT_Destroy calls it when a movie ends or is stopped.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_DestroySub
int sfadxt_DestroySub(AdxtObj *adxt) {
    ADXT_Destroy(adxt);
    return 0;
}

/* Keeps a sound player over a reset. Out: 0.
   SFADXT_Destroy calls it when the movie player is only being reset.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_SaveAdxtHn
int sfadxt_SaveAdxtHn(AdxtObj *adxt) {
    sfadxt_save_hn = adxt;
    return 0;
}

/* The sound part's step for "standby": nothing to do. Out: 0.
   Reached through sfadx_handler.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Standby
int SFADXT_Standby(void) {
    return 0;
}

/* The sound part's step for "start": lets the sound begin. Out: 0.
   Reached through sfadx_handler when a movie starts playing.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Start
int SFADXT_Start(SfdPly *h) {
    sfadxt_WaitStart(h, 0);
    return 0;
}

/* Pauses a movie's sound and its smoothed clock, or lets them carry on.
   sfadxt_WaitStart and sfadxt_DoPause call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_WtPause
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value) {
    ADXT_Pause(adxt, value);
    SFTST_Pause(blk, value);
}

/* Works out how many sound values one picture lasts, at a given sampling rate.
   SFADXT_Pause calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTimeOneFrmAudio
void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target) {
    int x;
    int y;
    SFTIM_GetTimeOneFrmVideo(blk, &x, &y);
    *result = UTY_MulDiv(target, x, y);
}

/* The movie decoder's sound part does not take this call; it reports error 0xFF000C03.
   Reached through sfadx_handler; a movie never needs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_GetWrite
void SFADXT_GetWrite(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000C03);
}

/* The movie decoder's sound part does not take this call; it reports error 0xFF000C03.
   Reached through sfadx_handler; a movie never needs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_AddWrite
void SFADXT_AddWrite(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000C03);
}

/* The movie decoder's sound part does not take this call; it reports error 0xFF000C03.
   Reached through sfadx_handler; a movie never needs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_GetRead
void SFADXT_GetRead(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000C03);
}

/* The movie decoder's sound part does not take this call; it reports error 0xFF000C03.
   Reached through sfadx_handler; a movie never needs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_AddRead
void SFADXT_AddRead(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000C03);
}

/* Sets the left-right position of one channel of a movie's sound.
   SFADXT_Create stores it in the movie player's table of sound calls.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_SetOutPan
void SFADXT_SetOutPan(SfdPly *h, int ch, int pan) {
    ADXT_SetOutPan(h->trn[3].hn.adxt->adxt, ch, pan);
}

/* Gives the left-right position of one channel of a movie's sound.
   SFADXT_Create stores it in the movie player's table of sound calls.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int SFADXT_GetOutPan(SfdPly *h, int ch) {
    return ADXT_GetOutPan(h->trn[3].hn.adxt->adxt, ch);
}

/* Sets the volume of a movie's sound.
   SFADXT_Create stores it in the movie player's table of sound calls.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void SFADXT_SetOutVol(SfdPly *h, int vol) {
    ADXT_SetOutVol(h->trn[3].hn.adxt->adxt, vol);
}

/* Gives the volume of a movie's sound.
   SFADXT_Create stores it in the movie player's table of sound calls.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int SFADXT_GetOutVol(SfdPly *h) {
    return ADXT_GetOutVol(h->trn[3].hn.adxt->adxt);
}

/* Puts silence in front of a movie's sound. Out: how many sound values of silence went in.
   sfadxt_AdjustSync calls it when the sound starts later than the pictures.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int sfadxt_InsertSilence(SfdPly *h, int nch, int nsmpl) {
    return ADXT_InsertSilence(h->trn[3].hn.adxt->adxt, nch, nsmpl);
}
