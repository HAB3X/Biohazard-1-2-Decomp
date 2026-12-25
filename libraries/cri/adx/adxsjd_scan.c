// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxsjd_scan.c */
/* CRI ADX stream decoder (ADXSJD): taking and freeing a handle, ending the library and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a pipe is CRI's queue of data (SJ)
   between two parts of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder
   (unpacker) turns packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxsjd_objs adxsjd_obj
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/adxcrs.h"

AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ] = {0};

short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap);
void adxsjd_clear(AdxSjdObj *sjd);

/* Shuts the sound decoders down: clears all the records.
   ADXT_Finish calls it when the sound library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Finish
void ADXSJD_Finish(void) {
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}

/* Makes a sound decoder: the worker that takes packed sound from one pipe and puts plain sound into one pipe for
   each channel. In: `sji`, the input pipe; `nch`, the channels; `sjo`, the output pipes (ring pipes). Out: the
   decoder, stopped, or 0 when none is free or no unpacker could be made.
   ADXT_Create calls it when it makes a sound player.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Create
AdxSjdObj *ADXSJD_Create(SfdSj *sji, int nch, SfdSj **sjo) {
    AdxSjdObj *sjd;
    SfdSj *sj0;
    void *buf;
    int bsize;
    int xsize;
    int i;
    int ch;

    sj0 = sjo[0];
    /* Step 1. Find a free record. */
    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        if (adxsjd_objs[i].used == 0) {
            break;
        }
    }
    if (i == ADXSJD_MAX_OBJ) {
        return 0;
    }
    sjd = &adxsjd_objs[i];
    /* Step 2. Make its unpacker, which writes straight into the first output pipe's memory. */
    buf = SJRBF_GetBufPtr(sj0);
    bsize = SJRBF_GetBufSize(sj0) / 2;
    xsize = SJRBF_GetXtrSize(sj0) / 2;
    sjd->adxb = ADXB_Create(nch, buf, bsize, bsize + xsize);
    if (sjd->adxb == 0) {
        return 0;
    }
    /* Step 3. Give the unpacker this decoder's "where does the sound go" function, note the pipes, and clear the
       state. */
    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    sjd->sji = sji;
    sjd->maxnch = nch;
    for (ch = 0; ch < nch; ch++) {
        sjd->sjo[ch] = sjo[ch];
    }
    sjd->stat = ADXSJD_STAT_STOP;
    adxsjd_clear(sjd);
    sjd->dtrpfunc = 0;
    sjd->dtrpobj = 0;
    sjd->dfltfunc = 0;
    sjd->dfltobj = 0;
    sjd->used = 1;
    return sjd;
}

/* Frees a sound decoder and its unpacker.
   ADXT_Destroy calls it when a sound player is freed.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Destroy
void ADXSJD_Destroy(AdxSjdObj *sjd) {
    AdxbObj *adxb;

    if (sjd != 0) {
        adxb = sjd->adxb;
        if (adxb != 0) {
            sjd->adxb = 0;
            ADXB_Destroy(adxb);
        }
        ADXCRS_Lock();
        memset(sjd, 0, sizeof(AdxSjdObj));
        ADXCRS_Unlock();
    }
}

/* Does one round of work for every sound decoder in use.
   The sound player's regular round runs it (ADXT_ExecServer) while sound plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxsjd.c ADXSJD_ExecServer
void ADXSJD_ExecServer(void) {
    AdxSjdObj *sjd = adxsjd_objs;
    int i;

    for (i = ADXSJD_MAX_OBJ - 1; i >= 0; i--, sjd++) {
        if (sjd->used == 1) {
            ADXSJD_ExecHndl(sjd);
        }
    }
}
