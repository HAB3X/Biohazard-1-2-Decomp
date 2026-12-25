// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_tlk.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_tlk.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). Words used here: a sound value (a sample) is one measurement of the sound
   wave (tens of thousands make a second); a pipe is CRI's queue of data (SJ) between two parts of the library, with two
   lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back
   into sound values; the sound player (ADXT) plays one sound from its start to its end. The words these comments use
   are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/adx_amp.h"
#include "cri/adx_crs.h"
#include "cri/adx_dcd3.h"
#include "cri/adx_errs.h"
#include "cri/adx_inis.h"
#include "cri/adx_rnap.h"
#include "cri/adx_sjd.h"
#include "cri/adx_stmc.h"
#include "cri/lsc_2.h"
#include "cri/ps2_rna.h"
#include "cri/structs_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

extern Sint32 adxt_tsvr_enter_cnt;

void adxt_start_sj(ADXT adxt, SJ sj);

/* Starts a sound player reading its sound from a stretch of a disc file. It runs when a sound player has read the
   head of its sound and is ready to stream the rest (adxt_stat_decinfo). In: `adxt`, the sound player; `fname`, `dir`,
   the file; `arg3` (the name the code gives it), where the stretch starts; `file_sct`, its size in disc blocks (2,048
   bytes each).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c adxt_start_stm
void adxt_start_stm(ADXT adxt, const Char8* fname, void* dir, s32 arg3, Sint32 file_sct)  {
    /* Step 1. Set the reader's waiting-area limits (blocks turned into bytes: << 11 is times 2,048) and its end-of-file
       settings (ADXSTM_SetEos with 25, the library's own value, not explained in its code), and put it
       back to the start. */
    ADXSTM_SetBufSize(adxt->stm, adxt->minsct << 11, adxt->maxsct << 11);
    ADXSTM_SetEos(adxt->stm, 25);
    ADXSTM_EntryEosFunc(adxt->stm, NULL, NULL);
    ADXSTM_Seek(adxt->stm, 0);
    /* Step 2. Drop whatever file it had and tie it to the new one. */
    ADXSTM_StopNw(adxt->stm);
    ADXSTM_ReleaseFileNw(adxt->stm);
    ADXSTM_BindFileNw(adxt->stm, fname, dir, arg3, file_sct);
    /* Step 3. Start the reader, and start the sound player on the pipe the reader fills. */
    ADXSTM_Start(adxt->stm);
    adxt_start_sj(adxt, adxt->sjf);
}

/* Says how far a sound has played, as a count of sound values and the number of values in a second. The game divides
   one by the other for the time in seconds, to keep things in step with music or a voice. In: `adxt`, the sound player;
   `ncount`, `tscale`, where to put the two numbers. ADXT_GetTime runs it (when movies and the game ask how far a sound
   has played).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c ADXT_GetTimeSfreq2
void ADXT_GetTimeSfreq2(ADXT adxt, Sint32* ncount, Sint32* tscale)  {
    Uint8 stat = adxt->stat;

    /* While playing: the values unpacked so far, less those still waiting to be heard. */
    if ((Uint32)(stat - 3) < 2) {
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount = (ADXSJD_GetDecNumSmpl(adxt->sjd) - (ADXRNA_GetNumData(adxt->rna) + ADXT_GetNumSmplObuf(adxt, 0))) +
                  adxt->decofst;
    /* After the end: the sound's full length in values, times 16 divided by the bits each value takes (a bit is one
       on-off value; 16 bits make a value of 0 to 65,535), plus the decoder's starting offset (decofst). */
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount *= (16 / ADXSJD_GetOutBps(adxt->sjd));
        *ncount += adxt->decofst;
    /* Otherwise: zero. */
    } else {
        *ncount = 0;
        *tscale = 1;
    }

    /* Add the sound player's time offset. */
    *ncount += adxt->time_ofst;
}

#if defined(TARGET_PS2)
#else
#endif

Sint32 ADXT_GetNumSmplObuf(ADXT adxt, Sint32 chno);

/* Does one round of work for the whole sound library: the decoders, every sound player in use, and the sound output.
   The library runs it on every screen refresh (60 times a second). If a round is already running, it does nothing.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c ADXT_ExecServer
void ADXT_ExecServer()  {
    Sint32 i;

    ADXCRS_Lock();

    if (adxt_tsvr_enter_cnt != 0) {
        ADXCRS_Unlock();
        return;
    }

    adxt_tsvr_enter_cnt = 1;
    ADXCRS_Unlock();

    ADXCRS_Lock();
    ADXSJD_ExecServer();
    adxt_tsvr_enter_cnt = 2;

    for (i = 0; i < ADXT_MAX_OBJ; i++) {
        if (adxt_obj[i].used == 1) {
            ADXT_ExecHndl(&adxt_obj[i]);
        }
    }

    adxt_tsvr_enter_cnt = 3;
    ADXRNA_ExecServer();
    adxt_tsvr_enter_cnt = 0;
    ADXCRS_Unlock();
}

extern char D_0021CB78[];

/* Starts a sound player on sound data that arrives through a pipe the caller supplies (a pipe is CRI's holder for
   data on its way from one part to another). Movies use this for their sound track: SFADXT_Create sets it up. A missing
   player or pipe is reported as an error (D_0021CB78, the error's text,
   numbered E02080812).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in adxt_3_f2.c.
   Versions: Japanese. */
void ADXT_StartSj(ADXT adxt, SJ sj) {
    if (adxt == NULL || sj == NULL) {
        ADXERR_CallErrFunc1(D_0021CB78);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, sj);
    /* The play mode (byte 2 of the player) becomes 3, play from a pipe; byte 0x98, whose use is not known yet,
       becomes 1. */
    ((signed char *)adxt)[2] = 3;
    ((signed char *)adxt)[0x98] = 1;
    ADXCRS_Unlock();
}
