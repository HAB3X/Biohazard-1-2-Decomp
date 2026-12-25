// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxb_2.c */
/* CRI ADX decoder (ADXB): starting a run of ADX blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c,
   changed to Outbreak's version: its ADXPD_EntryMono takes no right-channel buffer (decomp.me/scratch/U1KjU has that
   form), and ADXB_EvokeDecode has no Pro Logic II branch.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a channel is one track of a sound,
   such as the left or the right; the decoder (unpacker) turns packed sound data back into sound values; a loop is a
   stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXB_EvokeExpandMono configure_and_request_ADXB_mono_predictor_output_window_candidate
#define ADXB_EvokeDecode admit_ADXB_predictor_block_count_against_input_output_and_sample_budgets_candidate
#include "cri/adxb_ob.h" /* Outbreak's layout */

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Outbreak's ADXPD_EntryMono */
int configure_idle_ADX_predictor_mono_input_count_and_output_candidate(AdxPdObj *pd, unsigned char *ibuf, int nblk,
                                                                       short *obuf);
void ADXB_EvokeExpandSte(AdxbObj *obj, int n);

/* Starts the expanding worker on `n` blocks of one-channel ADX data.
   ADXB_EvokeDecode calls it for one-channel sound.
   Name: from Digimon World 4's decomp (CRI's own name); the symbol list still keeps a fan's label for it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EvokeExpandMono
void ADXB_EvokeExpandMono(AdxbObj *obj, int n) {
    AdxPdObj *pd;
    AdxDecPara *buf;
    buf = &obj->dp;
    pd = obj->xpd;
    /* Hand the worker the blocks and the place their sound goes, then start it. The long name below is a
       placeholder in the symbol list for Outbreak's form of CRI's ADXPD_EntryMono (see the note above its
       declaration). */
    configure_idle_ADX_predictor_mono_input_count_and_output_candidate(pd, (unsigned char *)buf->ibuf, n,
                                                                       buf->pcmbuf + buf->wpos);
    ADXPD_Start(pd);
}

/* Works out how many ADX blocks to unpack this round and starts the worker on them. The number is the smallest of:
   the blocks in hand, what the room allows, what fits before the end of the sound memory, and what is left before
   the loop's end.
   ADXB_ExecOneAdx calls it in each round of unpacking while an ADX sound plays.
   Name: from Digimon World 4's decomp (CRI's own name); the symbol list still keeps a fan's label for it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EvokeDecode
void ADXB_EvokeDecode(AdxbObj *obj) {
    AdxDecPara *buf = &obj->dp;
    int nblk;
    int size;
    int blksmpl;
    int pos;
    int end;
    int endblk;
    int sizeblk;
    int rest;
    int lim;
    int sizesmpl;
    int n;

    /* Step 1. The limits, each turned into whole blocks. */
    nblk = buf->niblk / buf->nch;
    size = buf->pcmbsize;
    blksmpl = buf->blknsmpl;
    pos = buf->wpos;
    end = buf->lp_nsmpl;

    endblk = (end + blksmpl - 1) / blksmpl;
    sizeblk = (size - pos + blksmpl - 1) / blksmpl;
    rest = blksmpl - (end + blksmpl - 1) % blksmpl - 1;

    lim = buf->nroom;
    sizesmpl = sizeblk * blksmpl;

    if (endblk < sizeblk) {
        if (pos + sizesmpl - rest < size) {
            sizeblk += 1;
        }
    }
    if (end < lim) {
        lim += rest;
    }

    /* Step 2. Take the smallest. */
    n = MIN(lim / blksmpl, nblk);
    n = MIN(endblk, n);
    n = MIN(sizeblk, n);

    /* Step 3. Start the worker, for one channel or two. */
    if (buf->nch == 2) {
        ADXB_EvokeExpandSte(obj, n);
    } else {
        ADXB_EvokeExpandMono(obj, n);
    }
}
