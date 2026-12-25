// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_sjd_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_sjd.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). Words used here: a header is the short description at the front of a sound
   file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound data back into sound
   values. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/adx_bahx.h"
#include "cri/adx_bsc.h"
#include "cri/adx_crs.h"
#include "cri/adx_dcd.h"
#include "cri/adx_errs.h"
#include "cri/adx_sjd.h"
#include "cri/sj_rbf.h"
#include "cri/cri_xpts.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

/* Puts a sound decoder's counts and its "reached this point" settings back to their starting values: the stopping
   point to "none" (-1), unk38 to the largest piece size, and everything else to 0 (unk98, unk2C to unk34 and unk3
   are values whose uses are not known yet). ADXSJD_Create and ADXSJD_Start run it when a decoder is made or
   started.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c adxsjd_clear
void adxsjd_clear(ADXSJD sjd)  {
    sjd->trap_num_samples = -1;
    sjd->unk38 = SJCK_LEN_MAX;
    sjd->unk98 = 0;
    sjd->unk2C = 0;
    sjd->unk30 = 0;
    sjd->unk34 = 0;
    sjd->trap_count = 0;
    sjd->trap_dt_len = 0;
    sjd->unk3 = 0;
}

void adxsjd_decode_prep(ADXSJD sjd);

#if defined(TARGET_PS2)
#else

void adxsjd_decexec_start(ADXSJD sjd);

#endif

void adxsjd_decexec_end(ADXSJD sjd);

#if defined(TARGET_PS2)
#else

void adxsjd_decexec_extra(ADXSJD sjd);

#endif

/* The second stage of decoding a sound: one round of unpacking. If the unpacker is idle it is handed the next data; it
   does a round; if it has finished its data (unpacker state 3) the results are collected. Formats that read their own
   data get an extra step: 10 and 11 (AHX speech), 15 (AC-3) and 20 (0x14, a format not named in this code).
   ADXSJD_ExecHndl runs it on each round of the sound library's work while a sound plays.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c adxsjd_decode_exec
void adxsjd_decode_exec(ADXSJD sjd)  {
    ADXB adxb = sjd->adxb;
    Sint16 format;

    if (ADXB_GetStat(adxb) == 0) {
        adxsjd_decexec_start(sjd);
    }

    ADXB_ExecHndl(adxb);

    if (ADXB_GetStat(adxb) == 3) {
        adxsjd_decexec_end(sjd);
    }

    format = adxb->format;

    if ((format == 0xA) || (format == 0x14) || (format == 0xB) || (format == 0xF)) {
        adxsjd_decexec_extra(sjd);
    }
}

/* Does one round of work for a sound decoder, by its stage: reading the header, or unpacking (state 2). The sound
   library's rounds run it for every decoder in use (ADXSJD_ExecServer), on every screen refresh.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_ExecHndl
void ADXSJD_ExecHndl(ADXSJD sjd)  {
    Sint8 state = sjd->state;

    if (state == 2) {
        adxsjd_decode_exec(sjd);
    } else if (state == 1) {
        adxsjd_decode_prep(sjd);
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
#if defined(TARGET_PS2)
#else
#endif
