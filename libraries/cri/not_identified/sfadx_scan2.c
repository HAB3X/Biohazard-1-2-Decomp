// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > sfadx_scan2.c */
/* CRI Sofdec audio element (ADX): the ended marks, pausing and the header values. Sofdec is CRI's film player: it
   plays the game's films (the opening and the cut-scenes), and this part looks after a film's sound track. The
   player calls these while a film plays.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"

void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);

/* Once the sound decoder has read the sound's header, notes the sound's total length (in sound values) and its
   sampling rate (sound values a second) for the film's clock, which keeps picture and sound together. In: `h`, the
   film player.
   Runs while a movie plays, in each round of the movie's sound work (sfadxt_ExecServerSub).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_HeadDecCallBack
void sfadxt_HeadDecCallBack(SfdPly *h) {
    SfdTim *tim = &h->tim;
    AdxtObj *adxt = h->trn[3].hn.adxt->adxt;
    int nsmpl;
    int sfreq;
    /* Only when no length is noted yet: the clock's queue of lengths is empty (read place = write place). Both values
       must be above 0, else nothing is noted. */
    if (tim->queue.wr == tim->queue.rd) {
        nsmpl = ADXT_GetNumSmpl(adxt);
        sfreq = ADXT_GetSfreq(adxt);
        if (nsmpl > 0 && sfreq > 0) {
            SFCON_WriteTotSmplQue(h, nsmpl, sfreq);
            return;
        }
    }
}

/* Says whether all of a film's sound data has come in (the input's "ended" mark). Runs while a movie plays, as the
   movie's sound part checks whether its sound has ended (sfadxt_ChkTermFlg). Out: the mark (0: not ended).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTermSrc
int sfadxt_GetTermSrc(SfdPly *h) {
    return SFBUF_GetTermFlg(h, h->trn[3].bufIn);
}

/* Says whether a film's sound output is marked as ended (all of it played). Runs while a movie plays, at the start of
   each round of the movie's sound work (sfadxt_ExecServerSub). Out: the mark (0: not ended).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTermDst
int sfadxt_GetTermDst(SfdPly *h) {
    return SFBUF_GetTermFlg(h, h->trn[3].bufOut[0]);
}

/* Sets or clears the "ended" mark of a film's sound output. Runs while a movie plays, when the movie's sound part finds
   its sound has ended (sfadxt_ChkTermFlg). In: `value`, 1 ended, 0 not.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_SetTermDst
void sfadxt_SetTermDst(SfdPly *h, int value) {
    SFBUF_SetTermFlg(h, h->trn[3].bufOut[0], value);
}

/* Pauses a film's sound or lets it carry on, as the film is paused or carries on. In: `value`, 1 pause, 0 carry on.
   Sound being held back for the start of the film stays held.
   Runs when the game pauses a movie or lets it carry on (SFADXT_Pause).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_DoPause
void sfadxt_DoPause(SfdPly *h, int value) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    SfdTst *blk = &h->tim.tst;
    AdxtObj *adxt = ctx->adxt;
    /* Pausing always goes through. Carrying on goes through only when the sound is not held back for the start (its
       own pause mark is not 1). */
    if (value != 0 || ctx->pause != 1) {
        sfadxt_WtPause(adxt, blk, value);
    }
}

/* Gives the sound part of a film's saved header record (the settings read from the start of the film's file); 0 when
   there is no record or the sound has no header. Runs as a movie starts and while it plays, when the movie's sound part
   needs the sound's settings (sfadxt_SetAdxtHd, sfadxt_GetNchSfreq), and when a movie jumps to another place
   (SFADXT_Seek).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_GetHd
SfdRecAudio *sfadxt_GetHd(SfdPly *h) {
    SfdRec *work = h->see.rec;
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    if (work == 0) {
        return 0;
    }
    if (ctx->noHdr > 0) {
        return 0;
    }
    return &work->audio;
}
