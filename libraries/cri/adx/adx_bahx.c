// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_bahx.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_bahx.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). Words used here: a sound value (a sample) is one measurement of the sound
   wave (tens of thousands make a second); a pipe is CRI's queue of data (SJ) between two parts of the library, with two
   lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back
   into sound values; AHX and AC-3 are two other ways of packing sound (AHX mostly for speech, AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/adx_bahx.h"
#include "cri/adx_bsc.h"
#include "cri/sj_3.h"

extern void (*ac3setsjifunc)(Sint32, SJ);

extern void (*ac3termsupplyfunc)(Sint32);

extern void (*ahxsetsjifunc)(Sint32, SJ);

extern void (*ahxsetdecsmplfunc)(Sint32, Sint32);

extern void (*ahxtermsupplyfunc)(Sint32);

/* Tells an unpacker's AC-3 part which pipe its packed data comes from (a pipe is CRI's holder for data on its way from
   one part to another), when it has such a part: unkBC, the unpacker's handle on its AC-3 part, is not empty.
   ADXSJD_SetInSj runs it when a sound player starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in adxac3_f2.c.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAc3InSj
void ADXB_SetAc3InSj(ADXB adxb, SJ sj)  {
    Sint32 unkBC = adxb->unkBC;

    if (unkBC != 0) {
        ac3setsjifunc(unkBC, sj);
    }
}

/* Notes how far AC-3 unpacking has got, in sound values and in frames of 1,536 values. ADXSJD_SetMaxDecSmpl runs it
   when the decoder is told how much to unpack.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAc3DecSmpl
void ADXB_SetAc3DecSmpl(ADXB adxb, Sint32 samples)  {
    adxb->ac3_dec_samples = samples;
    adxb->ac3_dec_frames = samples / 1536;
}

/* Tells an unpacker's AC-3 part that no more data is coming, when it has such a part (unkBC, its handle, is not
   empty). ADXSJD_TermSupply runs it when the sound's file has been read to its end.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_Ac3TermSupply
void ADXB_Ac3TermSupply(ADXB adxb)  {
    if (adxb->unkBC != 0) {
        ac3termsupplyfunc(adxb->unkBC);
    }
}

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif

/* Tells an unpacker's AHX part which pipe its packed data comes from (a pipe is CRI's holder for data on its way from
   one part to another), when it has such a part: unkB0, the unpacker's handle on its AHX part, is not empty. (AHX is
   CRI's format for speech.) ADXSJD_SetInSj runs it when a sound player starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in func_00122CB0_f2.c.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAhxInSj
void ADXB_SetAhxInSj(ADXB adxb, SJ sj)  {
    if (adxb->unkB0 != 0) {
        ahxsetsjifunc(adxb->unkB0, sj);
    }
}

/* Notes how far AHX unpacking has got, in sound values and in frames of 96 values, and tells the AHX part (unkB0, its
   handle, when not empty). ADXSJD_SetMaxDecSmpl runs it when the decoder is told how much to unpack.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAhxDecSmpl
void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 samples)  {
    if (adxb->unkB0 != 0) {
        ahxsetdecsmplfunc(adxb->unkB0, samples);
    }

    adxb->ahx_dec_samples = samples;
    adxb->ahx_dec_frames = samples / 96;
}

#if defined(TARGET_PS2)
#else
#endif

/* Tells an unpacker's AHX part that no more data is coming, when it has such a part (unkB0, its handle, is not
   empty). ADXSJD_TermSupply runs it when the sound's file has been read to its end.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_AhxTermSupply
void ADXB_AhxTermSupply(ADXB adxb)  {
    if (adxb->unkB0 != 0) {
        ahxtermsupplyfunc(adxb->unkB0);
    }
}
