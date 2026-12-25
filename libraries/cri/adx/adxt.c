// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt.c */
/* CRI ADX player: making and freeing a sound player, and what it plays.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a header is the short description
   at the front of a sound file (its rate, channels, loop points and so on); a pipe is CRI's queue of data (SJ) between
   two parts of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder
   (unpacker) turns packed sound data back into sound values; the sound player (ADXT) plays one sound from its start to
   its end; a scrambled sound needs its key text to unpack, a guard against copying; the error numbers and texts are
   CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define E02080810_ADXT_StartMemIdx_parameter_error D_0021D2E0
#define E8101207_can_t_create_sj_ADXT_StartMemIdx D_0021D310
#endif
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/adxrna.h"
#include "cri/adxcrs.h"
#include "cri/cri_adxf.h"

/* a big-endian word of an ACX file */
#define ACX_WORD(x) \
    ((int)((((unsigned int)(x) >> 24) | ((x) << 24)) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00))))

extern char E02080805_ADXT_Destroy_parameter_error[];
extern char E02080840_ADXT_SetSvrFreq_parameter_error[];
extern char E02080811_ADXT_StartAfs_parameter_error[];
extern char E8101202_ADXT_StartAfs_can_t_open[];
extern char E02080809_ADXT_StartMem2_parameter_error[];
extern char E02080807_ADXT_StartFname_parameter_error[];
extern char E02080810_ADXT_StartMemIdx_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMemIdx[];
extern char E02080860_ADXT_SetKeyString_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMem[];
extern char D_0021CB28[]; /* "E02080804 ADXT_Create: parameter error" */
extern int adxt_def_svrfreq;

void adxt_detach_ac3(AdxtObj *adxt);
void ADX_SetDecodeSteAsMonoSw(int sw);

/* Stops a sound player and frees it with everything it made: its sound output, decoder, file reader, file queue,
   pipes and loudness meter. The game calls it when it no longer needs a sound player. A missing player is reported
   as an error.
   ADXT_DestroyAll and the movie code (sfadxt_DestroySub) free players with it, and ADXT_Create uses it to undo a
   half-made player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_Destroy
void ADXT_Destroy(AdxtObj *adxt) {
    AdxStmObj *stm;
    int i;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080805_ADXT_Destroy_parameter_error);
        return;
    }
    adxt_detach_ac3(adxt);
    ADXT_DetachPl2(adxt);
    if (adxt->used == 1) {
        ADXT_Stop(adxt);
    }
    if (adxt->rna != 0) {
        Ps2Rna *rna = adxt->rna;
        adxt->rna = 0;
        ADXRNA_Destroy(rna);
    }
    if (adxt->sjd != 0) {
        AdxSjdObj *sjd = adxt->sjd;
        adxt->sjd = 0;
        ADXSJD_Destroy(sjd);
    }
    if ((stm = adxt->stm) != 0) {
        adxt->stm = 0;
        ADXSTM_EntryEosFunc(stm, 0, 0);
        ADXSTM_Destroy(stm);
    }
    if (adxt->lsc != 0) {
        LscObj *lsc = adxt->lsc;
        adxt->lsc = 0;
        LSC_Destroy(lsc);
    }
    ADXCRS_Lock();
    if (adxt->sjf != 0) {
        SfdSj *sj = adxt->sjf;
        adxt->sjf = 0;
        sj->vtbl->destroy(sj);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        if (adxt->sjo[i] != 0) {
            SfdSj *sj = adxt->sjo[i];
            adxt->sjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsji[i] != 0) {
            SfdSj *sj = adxt->ampsji[i];
            adxt->ampsji[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsjo[i] != 0) {
            SfdSj *sj = adxt->ampsjo[i];
            adxt->ampsjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
    }
    if (adxt->amp != 0) {
        AdxAmpObj *amp = adxt->amp;
        adxt->amp = 0;
        ADXAMP_Destroy(amp);
    }
    memset(adxt, 0, sizeof(AdxtObj));
    adxt->used = 0;
    ADXCRS_Unlock();
}

/* Sets how many rounds a second a sound player takes itself to be run at. A missing player is reported as an error.
   The game calls it when it sets up its three sound streams (init_audio_streams); the movie code calls it too.
   Name: from the game's own text ("ADXT_SetSvrFreq: parameter error").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_SetSvrFreq
void ADXT_SetSvrFreq(AdxtObj *adxt, int freq) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080840_ADXT_SetSvrFreq_parameter_error);
        return;
    }
    adxt->svrfreq = freq;
}

/* Switches mono for all sound on or off (`flag`): when on, two-channel sounds are mixed down to one as they are
   unpacked.
   The game calls it to switch its sound between mono and stereo (forward_stream_parameter_and_return_zero).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void ADXT_SetOutputMono(int flag) {
    ADX_SetDecodeSteAsMonoSw(flag);
}

/* Sets the key text for a sound player's scrambled sound. A missing player is reported as an error.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 1 also has its own copy in adxt_0_ADXT_SetKeyString_f1.c.
   Games: Both games.
   Versions: Japanese. */
void ADXT_SetKeyString(AdxtObj *adxt, char *str) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080860_ADXT_SetKeyString_parameter_error);
        return;
    }
    ADXSJD_SetExtString(adxt->sjd, str);
}

/* Starts playing one sound from an AFS archive. This is how the game starts a piece of music or a voice line by
   number. In: `adxt`, the sound player; `ptid`, the archive; `flid`, the sound's number in it. The file itself starts
   being read at the sound player's next round, once whatever was playing has stopped.
   The game starts its music and voices this way (start_ADXT_archive_member, start_named_AFS_member and others in
   options.c).
   Name: from the game's own text ("ADXT_StartAfs: parameter error").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_StartAfs
void ADXT_StartAfs(AdxtObj *adxt, int ptid, int flid) {
    char idstr[16];
    void *dir;
    int ofst;
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080811_ADXT_StartAfs_parameter_error);
        return;
    }
    /* Step 1. Stop what is playing, and find where the sound lies in the archive. */
    ADXT_Stop(adxt);
    if (ADXF_GetFnameRangeEx(ptid, flid, adxt->fnbuf, &dir, &ofst, &nsct) != 0) {
        return;
    }
    /* Step 2. A sound player with no file reader cannot play from the disc: report it and mark the sound player
       failed. */
    if (adxt->stm == 0) {
        ADXERR_ItoA2(ptid, flid, idstr, 16);
        ADXERR_CallErrFunc2(E8101202_ADXT_StartAfs_can_t_open, idstr);
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    } else {
        /* Step 3. Note the file and the stretch of it to read, and mark the sound player as "reading the header",
           with a request to start the file reader. */
        adxt->fname = adxt->fnbuf;
        adxt->dir = dir;
        adxt->ofst = ofst;
        adxt->nsct = nsct;
        adxt->stat = ADXT_STAT_DECINFO;
        adxt->stm_req = 1;
        adxt->pmode = ADXT_PMODE_AFS;
        adxt->lnkflg = 0;
    }
}

/* Starts playing a sound file by name. In: `adxt`, the sound player; `fname`. The file itself starts being read at the
   player's next round, once whatever was playing has stopped.
   No code in either game calls it.
   Name: from the game's own text ("ADXT_StartFname: parameter error").
   Games: Both games.
   Versions: Japanese. */
void ADXT_StartFname(AdxtObj *adxt, char *fname) {
    if (adxt == 0 || fname == 0) {
        ADXERR_CallErrFunc1(E02080807_ADXT_StartFname_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    strcpy(adxt->fnbuf, fname);
    adxt->fname = adxt->fnbuf;
    adxt->dir = 0;
    adxt->ofst = 0;
    adxt->nsct = 0xFFFFF;
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->stm_req = 1;
    adxt->pmode = ADXT_PMODE_FNAME;
    adxt->lnkflg = 0;
}

/* Starts playing a sound that is held whole in memory, when its size is not known: it passes 0x40000000 bytes
   (1 GB, more than any sound) on to ADXT_StartMem2 as the size.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void ADXT_StartMem(AdxtObj *adxt, char *data) {
    ADXT_StartMem2(adxt, data, 0x40000000);
}

/* Starts playing a sound that is held whole in memory. In: `adxt`, the player; `data`, `size`, the sound (`size` in
   bytes). A fixed-memory pipe is made over the sound and the decoder started on it. No code in either game plays
   sound this way: only ADXT_StartMem calls it, and nothing calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_StartMem2
void ADXT_StartMem2(AdxtObj *adxt, char *data, int size) {
    SfdSj *sj;

    if (adxt == 0 || data == 0 || size < 0) {
        ADXERR_CallErrFunc1(E02080809_ADXT_StartMem2_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    sj = SJMEM_Create(data, size);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMem);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0;
    ADXCRS_Unlock();
}

/* Starts playing one sound out of a bundle of sounds held in memory (an "ACX" file, which begins with a table of
   where each sound starts). In: `adxt`, the sound player; `acx`, the bundle; `no`, the sound's number.
   No code in either game calls it.
   Name: from the game's own text ("ADXT_StartMemIdx: parameter error").
   How the games differ: File 2 also has its own copy in adxt_3_f2.c.
   Games: Both games.
   Versions: Japanese. */
void ADXT_StartMemIdx(AdxtObj *adxt, AcxHeader *acx, int no) {
    SfdSj *sj;

    if (adxt == 0 || acx == 0 || no < 0) {
        ADXERR_CallErrFunc1(E02080810_ADXT_StartMemIdx_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (no >= ACX_WORD(acx->count) || no < 0) {
        return;
    }
    ADXCRS_Lock();
    /* Make a fixed-memory pipe over the sound: the bundle's table gives where it starts; its size is not known, so
       0x40000000 bytes (1 GB) is given. match: written (acx->ent + no)->ofst, as the plainer acx->ent[no].ofst does
       not rebuild the original bytes. */
    sj = SJMEM_Create((char *)acx + ACX_WORD((acx->ent + no)->ofst), 0x40000000);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMemIdx);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0;
    ADXCRS_Unlock();
}

/* Makes a sound player: everything needed to play one stream of music or one voice. The game makes its three sound
   streams' players with it at start-up and when a game starts (init_audio_streams), and the movie code makes its own
   (sfadxt_CreateEx). In: `maxnch`, the most channels (2 for stereo); `work`, `worksize`, memory for its areas
   (`worksize` in bytes). Out: the sound player, or 0 when no record is free or a part could not be made.
   Name: from the game's own text ("ADXT_Create: parameter error").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_Create
AdxtObj *ADXT_Create(int maxnch, char *work, int worksize) {
    AdxtObj *adxt;
    char *buf;
    int rest;
    int i;
    int id;

    /* Step 1. Start the work memory on a 64-byte boundary and check the values. */
    buf = (char *)(((int)work + 63) & ~63);
    rest = worksize - (buf - work);
    if (maxnch < 0 || work == 0 || worksize < 0) {
        /* Report "E02080804 ADXT_Create: parameter error" (D_0021CB28 is the place in the program's data where that
           message sits; it has no name yet). */
        ADXERR_CallErrFunc1(D_0021CB28);
        return 0;
    }
    /* Step 2. Find a free player record. */
    for (id = 0; id < ADXT_MAX_OBJ; id++) {
        if (adxt_obj[id].used == 0) {
            break;
        }
    }
    if (id == ADXT_MAX_OBJ) {
        return 0;
    }
    adxt = &adxt_obj[id];
    memset(adxt, 0, sizeof(AdxtObj));
    /* Step 3. Divide the work memory. First an area of unpacked sound for each channel: 0x40C0 bytes (16,576), which
       is 0x2060 (8,288) sound values of 2 bytes, of them a ring of 0x2000 (8,192) values and spare room after it.
       Then the area for packed data from the disc: what is left, less 0x124 bytes (292), cut down to whole 2,048-byte
       disc blocks, with 0x24 bytes (36) of spare room after it. The 256 bytes after that hold the file name. */
    adxt->maxnch = maxnch;
    adxt->ibuf = buf + maxnch * 0x40C0;
    adxt->obuf = buf;
    adxt->obufsize = 0x2000;
    adxt->obufdist = 0x2060;
    adxt->ibufbsize = (rest - maxnch * 0x40C0 - 0x124) / 2048 * 2048;
    adxt->ibufxsize = 0x24;
    adxt->fnbuf = adxt->ibuf + (adxt->ibufbsize + adxt->ibufxsize);
    adxt->sji = 0;
    /* Step 4. Make the parts in order: the input pipe, the file reader that fills it, an output pipe for each
       channel, the decoder between them, the sound output, and the file queue. Any failure jumps (goto) to `fail`
       below, which frees everything made so far. */
    adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibufbsize, adxt->ibufxsize);
    if (adxt->sjf == 0) {
        goto fail;
    }
    adxt->stm = ADXSTM_Create(adxt->sjf, 0);
    if (adxt->stm == 0) {
        goto fail;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] = SJRBF_Create(adxt->obuf + adxt->obufdist * i * 2, adxt->obufsize * 2,
                                    (adxt->obufdist - adxt->obufsize) * 2);
        if (adxt->sjo[i] == 0) {
            goto fail;
        }
    }
    adxt->sjd = ADXSJD_Create(adxt->sjf, maxnch, adxt->sjo);
    if (adxt->sjd == 0) {
        goto fail;
    }
    adxt->rna = ADXRNA_Create(adxt->sjo, maxnch);
    if (adxt->rna == 0) {
        goto fail;
    }
    adxt->lsc = LSC_Create(adxt->sjf);
    if (adxt->lsc == 0) {
fail: /* match: the clean-up sits here, inside the last check; at the function's end it does not rebuild the bytes */
        ADXT_Destroy(adxt);
        return 0;
    }
    /* Step 5. Set the starting values: volume and positions as the sound's header asks, looping allowed, no errors,
       automatic recovery on. */
    LSC_SetStmHndl(adxt->lsc, adxt->stm);
    adxt->svrfreq = adxt_def_svrfreq;
    adxt->outvol = 0;
    adxt->maxsct = adxt->ibufbsize / ADXT_SCT_LEN;
    adxt->minsct = (float)adxt->maxsct * 0.85f;
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = -128;
    }
    adxt->outbalance = 0;
    adxt->lpflg = 1;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = 1;
    adxt->pause_flag = 0;
    adxt->time_ofst = 0;
    adxt->lnkflg = 0;
    adxt->used = 1;
    return adxt;
}
