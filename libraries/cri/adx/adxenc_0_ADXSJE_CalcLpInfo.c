// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_CalcLpInfo.c */
/* CRI ADX encoder (ADXSJE): placing a loop.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on); a loop is a stretch of a sound that plays again and again, as music does; the sound player (ADXT) plays one
   sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxdcd.h"

int adxsje_nsmpl_to_ofst(int nch, int hdrlen, int nsmpl);

/* Works out the layout of a looping ADX sound before it is packed. A loop must start on a block boundary, and the
   block must start on a disc-block boundary (2,048 bytes), so that the sound player can jump straight to it. In: `nch`,
   the channels; `spos`, `epos`, the loop's start and end in sound values; then where to put the header's length, how
   many silent values to add in front, and the loop's start and end in bytes.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXSJE_CalcLpInfo
void ADXSJE_CalcLpInfo(int nch, int spos, int epos, int *hdrlen, int *ins_nsmpl, int *sofst, int *eofst) {
    int blk;
    int nblk;
    int body;
    int hdr;
    int tail;

    blk = nch == 1 ? 64 : 32;
    *ins_nsmpl = (blk - spos % blk) % blk;
    nblk = (spos + *ins_nsmpl) / 32 * nch;
    body = nblk * 18;
    hdr = ADX_CalcHdrInfoLen(1, 0, 4, 4);
    tail = (2048 - (body + hdr + 4) % 2048) % 2048;
    *hdrlen = hdr + tail;
    *sofst = adxsje_nsmpl_to_ofst(nch, *hdrlen, spos + *ins_nsmpl);
    *eofst = adxsje_nsmpl_to_ofst(nch, *hdrlen, epos + *ins_nsmpl);
}
